#include "stm32f10x.h"                  // Device header
#include "delay.h"

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOA, GPIO_Pin_8);
}
void LED_Shine(uint16_t time)
{
	  GPIO_ResetBits(GPIOA,GPIO_Pin_8);  //PG7输出低电平
	  Delay_ms(time);
	  GPIO_SetBits(GPIOA,GPIO_Pin_8);  //PG7输出低电平
	  Delay_ms(time);
}
