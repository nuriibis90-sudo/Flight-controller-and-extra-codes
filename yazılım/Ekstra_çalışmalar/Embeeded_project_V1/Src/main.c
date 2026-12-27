#include "stm32f4xx.h"
#include <stdio.h>

// --- KULLANICI AYARLARI ---
#define THRESHOLD_VALUE 1500  // Bu değeri mikrofonun KY-037 hassasiyetine göre ayarlamalısın
#define SAMPLES_PER_SEC 100   // Saniyede alınacak örneklem (Sampling Rate)

// --- GLOBAL DEĞİŞKENLER ---
volatile uint32_t window_max = 0;
volatile uint32_t window_min = 4095; // 12-bit ADC max değeri
volatile uint16_t sample_count = 0;
volatile uint32_t event_count = 0;
volatile uint32_t seconds = 0;

// --- FONKSİYON PROTOTİPLERİ ---
void RCC_Config(void);
void GPIO_Config(void);
void UART2_Config(void);
void ADC1_Config(void);
void TIM2_Config(void);
uint16_t ADC_Read(void);
void UART2_SendChar(char c);
void UART2_SendString(char* str);

int main(void) {
    // Tüm birimleri sırayla kuruyoruz (HAL kullanılmaz, doğrudan register[cite: 1, 2])
    RCC_Config();
    GPIO_Config();
    UART2_Config();
    ADC1_Config();
    TIM2_Config();

    UART2_SendString("Sistem Baslatildi. Akustik Dinleme Modunda...\r\n");

    while (1) {
        // İşlemler Timer Kesmesi (TIM2_IRQHandler) içinde asenkron yapılıyor.
        // Ana döngü uyuyabilir veya başka görevler yapabilir.
    }
}

// 1. CLOCK (SAAT) AYARLARI[cite: 2]
void RCC_Config(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;   // GPIOA saatini aç (Mikrofon, LED, UART için)
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;  // USART2 saatini aç
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;    // ADC1 saatini aç
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;    // TIM2 saatini aç
}

// 2. PİN AYARLARI[cite: 2]
void GPIO_Config(void) {
    // PA0 -> ADC_IN0 (Mikrofon) | Analog Mod (11)
    GPIOA->MODER |= (3 << 0);

    // PA5 -> Çıkış Pini (LED) | Output Mod (01)
    GPIOA->MODER &= ~(3 << 10);
    GPIOA->MODER |=  (1 << 10);

    // PA2 -> USART2_TX | Alternate Function Mod (10)
    GPIOA->MODER &= ~(3 << 4);
    GPIOA->MODER |=  (2 << 4);
    GPIOA->AFR[0] |= (7 << 8); // PA2 için AF7 (USART2) seçimi
}

// 3. UART AYARLARI (LOGLAMA İÇİN)[cite: 1, 2]
void UART2_Config(void) {
    // 16 MHz varsayılan saat frekansında 115200 Baud Rate hesaplaması
    // USARTDIV = 16.000.000 / (16 * 115200) = 8.6805
    // Mantissa = 8 (0x8), Kesir (Fraction) = 0.6805 * 16 = 10.88 -> 11 (0xB)
    USART2->BRR = 0x08B;

    // UART'ı ve İleticiyi (TX) aktif et
    USART2->CR1 |= USART_CR1_TE | USART_CR1_UE;
}

// 4. ADC AYARLARI[cite: 1, 2]
void ADC1_Config(void) {
    ADC1->SQR3 = 0; // Channel 0 (PA0) okuyacağız
    ADC1->CR2 |= ADC_CR2_ADON; // ADC birimini uyandır
    for(volatile int i=0; i<10000; i++); // Stabilize olması için çok kısa bekleme
}

// 5. TIMER AYARLARI (KESME TABANLI ÖRNEKLEME)[cite: 1, 2]
void TIM2_Config(void) {
    // Sistem Saati = 16 MHz.
    // 16.000.000 / 16.000 = 1000 Hz (1 ms tick süresi)
    TIM2->PSC = 16000 - 1;
    // 1000 Hz / 10 = 100 Hz (Saniyede 100 kez kesme)
    TIM2->ARR = 10 - 1;

    TIM2->DIER |= TIM_DIER_UIE; // Update Interrupt Enable
    NVIC_EnableIRQ(TIM2_IRQn);  // NVIC üzerinden TIM2 kesmesini aç

    TIM2->CR1 |= TIM_CR1_CEN;   // Timer'ı başlat
}

// --- YARDIMCI FONKSİYONLAR ---

uint16_t ADC_Read(void) {
    ADC1->CR2 |= ADC_CR2_SWSTART; // Çevirimi başlat
    while (!(ADC1->SR & ADC_SR_EOC)); // Çevirimin bitmesini bekle
    return ADC1->DR; // Sonucu döndür
}

void UART2_SendChar(char c) {
    while (!(USART2->SR & USART_SR_TXE)); // TX tamponu boşalana kadar bekle
    USART2->DR = c; // Karakteri gönder
}

void UART2_SendString(char* str) {
    while (*str) {
        UART2_SendChar(*str++);
    }
}

// --- TIMER 2 KESME YAKALAYICI (INTERRUPT HANDLER) ---
// Her 10 milisaniyede (100 Hz) bir burası otomatik çalışır
void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF; // Kesme bayrağını temizle

        uint16_t current_sample = ADC_Read(); // Mikrofondan okuma yap

        // Sinyalin dip ve tepe noktalarını yakala
        if (current_sample > window_max) window_max = current_sample;
        if (current_sample < window_min) window_min = current_sample;

        sample_count++;

        // 1 Saniyelik pencere dolduğunda analiz yap (100 örneklem)
        if (sample_count >= SAMPLES_PER_SEC) {
            seconds++;
            uint32_t activity_metric = window_max - window_min; // Peak-to-Peak hesabı
            char log_buffer[100];

            // Eşik değerini aşarsa (Örneğin bir alkış veya yüksek konuşma)
            if (activity_metric > THRESHOLD_VALUE) {
                event_count++;
                GPIOA->ODR |= (1 << 5); // LED YAK (Alarm)
                sprintf(log_buffer, "[%lus] OLAY ALGILANDI! Aktivite: %lu | Toplam Olay: %lu\r\n", seconds, activity_metric, event_count);
            }
            // Sessiz veya arka plan gürültüsü ise
            else {
                GPIOA->ODR &= ~(1 << 5); // LED SÖNDÜR
                sprintf(log_buffer, "[%lus] Sessiz. Arka Plan Aktivitesi: %lu\r\n", seconds, activity_metric);
            }

            UART2_SendString(log_buffer); // Sonucu UART üzerinden terminale yolla

            // Bir sonraki 1 saniyelik ölçüm için değişkenleri sıfırla
            sample_count = 0;
            window_max = 0;
            window_min = 4095;
        }
    }
}
