/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "BSP_CD4051.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void CD4051_Init(void)
{
	GPIO_InitTypeDef GPIO_Structure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	GPIO_Init(GPIOC,&GPIO_Structure);
	
	GPIO_ResetBits(GPIOC,GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9);
}
void CD4051_Write(uint16_t Channel)
{
	if(Channel == 0)
	{
		Pin_A_L;
		Pin_B_L;
		Pin_C_L;
	}
	if(Channel == 1)
	{
		Pin_A_H;
		Pin_B_L;
		Pin_C_L;
	}
	if(Channel == 2)
	{
		Pin_A_L;
		Pin_B_H;
		Pin_C_L;
	}
	if(Channel == 3)
	{
		Pin_A_H;
		Pin_B_H;
		Pin_C_L;
	}
	if(Channel == 4)
	{
		Pin_A_L;
		Pin_B_L;
		Pin_C_H;
	}
	if(Channel == 5)
	{
		Pin_A_H;
		Pin_B_L;
		Pin_C_H;
	}
	if(Channel == 6)
	{
		Pin_A_L;
		Pin_B_H;
		Pin_C_H;
	}
	if(Channel == 7)
	{
		Pin_A_H;
		Pin_B_H;
		Pin_C_H;
	}
}
/* Main ---------------------------------------------- */