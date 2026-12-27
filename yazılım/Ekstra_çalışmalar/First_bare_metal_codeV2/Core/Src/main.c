#include"stm32f4xx.h"

void RCC_Config(void);
void Pin_Config(void);

int main(){
	RCC_Config();
	Pin_Config();

	while(1){
		if((GPIOC->IDR & (1<<13))==0){
			GPIOA->BSRR = (1<<5);
		}else{
			GPIOA->BSRR = (1<<21);
		}
	}

}

void RCC_Config(void){
	RCC->AHB1ENR |= (1<<0); // GPIOA CLK is active
	RCC->AHB1ENR |= (1<<2); // GPIOC CLK is active
}

void Pin_Config(void){
	GPIOA->MODER &= ~(3<<10); //masking process for the cleaning previous command
	GPIOA->MODER |= (1<<10); // PA5 pin is an output pin now
	GPIOA->OTYPER &= (0<<5); // push pull mode is arranged
	GPIOA->PUPDR &= (0<<10); // NO PULL-DOWN OR PULL UP RES REQ.

	GPIOC->MODER &= (0<<26); // PC13 PIN ARRANGED INPUT MODE
	GPIOC->PUPDR &= (0<<26); // MASKING FOR PULL-DOWN AND PULL-UP MODE
	GPIOC->PUPDR |= (2<<26); // PULL DOWN MODE ACTIVATED
}
