//PROJECT->3
//PROJECT-> GENERATE PWM SIGNAL
#include<stdint.h>
// BASE ADDRESS OF PERIPHERALS
#define RCC_BASE             0x40023800U
#define TIM3_BASE            0x40000400U
//BASE ADDRESS OF GPIOB
#define GPIOB_BASE           0x40020400U
#define RCC_AHB1ENR        (*(volatile uint32_t *)(RCC_BASE + 0X30))
#define RCC_APB1ENR        (*(volatile uint32_t *)(RCC_BASE + 0X40))
// CONTROL REGISTER FOR GPIOB
#define GPIOB_MODER       (*(volatile uint32_t *)(GPIOB_BASE + 0X00U))
#define GPIOB_OSPEEDR     (*(volatile uint32_t *)(GPIOB_BASE + 0X08U))
#define GPIOB_PUPDR       (*(volatile uint32_t *)(GPIOB_BASE + 0X0CU))
#define GPIOB_AFRL        (*(volatile uint32_t *)(GPIOB_BASE + 0X20U))
// TIMER 3 REGISTERS
#define TIM3_CR1          (*(volatile uint32_t *)(TIM3_BASE + 0X00U))
#define TIM3_CNT          (*(volatile uint32_t *)(TIM3_BASE + 0X24U))
#define TIM3_PSC          (*(volatile uint32_t *)(TIM3_BASE + 0X28U))
#define TIM3_ARR          (*(volatile uint32_t *)(TIM3_BASE + 0X2C))
#define TIM3_CCMR1        (*(volatile uint32_t *)(TIM3_BASE + 0X18U))
#define TIM3_CCER         (*(volatile uint32_t *)(TIM3_BASE + 0X20U))
#define TIM3_CCR1         (*(volatile uint32_t *)(TIM3_BASE + 0X34U))
int main(void){
	//ENABLE CLOCK TO GPIOB
	RCC_AHB1ENR |=(1U<<1);
	//ENABLE CLOCK TO TIM3
	RCC_APB1ENR |=(1U<<1);
	//CLEARING THE PB4 MODE
	GPIOB_MODER &=~(3U<<8);
	//SETTING PB4 TO ALTERNATE FUNCTION MODE
	GPIOB_MODER |=(2U<<8);
	//RESETTIN AND SETTING PB4 T0 '11' HIGH
	GPIOB_OSPEEDR &=~(3U<<8);
	GPIOB_OSPEEDR |=(3U<<8);
	// CLEARING BITS TO MAKE IT NO PULL UP AND PULL DOWN
	GPIOB_PUPDR &=~(3u<<8);
	// SELECTING TIM3 AS ALTERNATE FUNCTION
	GPIOB_AFRL &=~(15U<<16);
	GPIOB_AFRL  |=(2U<<16);

	TIM3_PSC =1599U;// SYSTEM CLOCK IS 16MHZ /1599 ->1MHZ
	//ENABLE'S THE BUFFER FOR ARR
	TIM3_CR1 |=(1U<<7);
	TIM3_ARR=99U;
	// MAKE CH1 AS OUTPUT
	TIM3_CCMR1 &=~(3U<<0);
	TIM3_CCMR1 |=(1U<<3);
	//PWM MODE 1
	TIM3_CCMR1 &=~(7U<<4);
	TIM3_CCMR1 |=(6U<<4);
	TIM3_CCER  |=(1U<<0);// MADE CC1E AS OUTPUT
	TIM3_CCER &=~(1U<<1);//MADE POLARITY AS ACTIVE HIGH
	TIM3_CCR1=10;        //MADE 10% DUTY CYCLE
	TIM3_CR1 |= (1U << 0);// COUNTER IS TURNED ON


}


