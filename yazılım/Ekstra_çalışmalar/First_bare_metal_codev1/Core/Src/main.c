#include"stm32f4xx.h"

void RCC_Config(void);
void Pin_Config(void);
void Output_Config(void);
int main(){
	RCC_Config();
	Pin_Config();
	Output_Config();
	while(1){
		GPIOA->BSRR = (1<<5);
		for(volatile uint32_t i=0;i<8000000;i++);
		GPIOA->BSRR = (1<<21);
		for(volatile uint32_t j=0;j<8000000;j++);
	}
}

void RCC_Config(void){
	RCC->AHB1ENR |= (1<<0); // GPIOA bus CLK açıldı
}

void Pin_Config(void){
	GPIOA->MODER &= ~(3<<10); //reset atıldı
	GPIOA->MODER |= (1<<10); //output oldu
}

void Output_Config(void){
	GPIOA->OTYPER &= (1<<5);//push pull output aranged
	GPIOA->PUPDR &= ~(3<<10);// no pull down-pull up ress
}

