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
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOC,&GPIO_Structure);
	
	GPIO_ResetBits(GPIOC,GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3);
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

