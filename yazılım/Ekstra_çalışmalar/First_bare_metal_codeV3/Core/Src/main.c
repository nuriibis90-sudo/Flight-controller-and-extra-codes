#include"stm32f4xx.h"

void RCC_Config(void);
void Pin_Config(void);
void USART_Config(void);
void Send_Data(uint8_t c);
int main(){
	RCC_Config();
	Pin_Config();
	USART_Config();
	while(1){
		Send_Data('B');
		for(uint32_t i=0; i<8000000;i++);
	}

}

void RCC_Config(void){
	RCC->AHB1ENR |= (1<<0); // A bus clk is started
	RCC->APB1ENR |= (1<<17); // USART clk is started
}

void Pin_Config(void){
	GPIOA->MODER &= ~(3<<4); // masking for cleaning
	GPIOA->MODER |= (2<<4); //PA2 pin is configured to

	GPIOA->AFR[0] &= ~(15<<8); //[0] 0 and 7 pins represented ; [1] 8 and 15 pins represented
	GPIOA->AFR[0] |= (7<<8); //AFR7 just connected to USART gate
}

void USART_Config(void){
	USART2->BRR = 0x0683; // f(internal_clk)/baud rate x 16 ; 16 bit you can see 12 bit mantissa 4 bit is fractional part
	USART2->CR1 = (1<<3) | (1<<13); // CR1 is controlling the UART protocol 16 bit length therefore 4 bit is >USART enable 13 bit is transmitter is enable bits
}

void Send_Data(uint8_t c){
	while((USART2->SR & (1<<7)) == 0){//

	}
	USART2->DR = (uint8_t) c;// C variable converge into to the 8 bits data
}
