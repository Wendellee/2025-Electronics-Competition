/* Introduce ----------------------------------------- *
	PF9	LED0
	PF10	LED1
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "BSP_LWX_Signal_Relay.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/* Main ---------------------------------------------- */
void Signal_Relay_Init(void)//PB1 PB2
{
	GPIO_InitTypeDef GPIO_Structure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOB,&GPIO_Structure);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_1 | GPIO_Pin_2);  //PG7Êä³öµÍµçÆ½
}

void Signal_Relay_OFF(void)
{
	GPIO_SetBits( GPIOB, GPIO_Pin_1 );
	GPIO_SetBits( GPIOB, GPIO_Pin_2 );
}

void Signal_Relay_ON(void)
{
	GPIO_ResetBits( GPIOB, GPIO_Pin_1 );
	GPIO_ResetBits( GPIOB, GPIO_Pin_2 );
}




