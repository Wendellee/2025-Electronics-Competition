/*
*********************************************************************************************************
*
*	模块名称 : BSP_HC4052
*	文件名称 : BSP_HC4052.c
*	版    本 : V1.0
*	说    明 : 控制HC4052
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-11-24  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ------------------------------------------- */
#include "BSP_HC4052.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void HC4052_Init(void)
{
	GPIO_InitTypeDef GPIO_Structure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE,ENABLE);
	
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOE,&GPIO_Structure);
	
	GPIO_ResetBits(GPIOE,GPIO_Pin_12 | GPIO_Pin_13);
}
void HC4052_Write(uint16_t Channel)
{
	if(Channel == 0)
	{
        Pin_S0_L;
        Pin_S1_L;
	}
	if(Channel == 1)
	{
        Pin_S0_H;
        Pin_S1_L;
	}
	if(Channel == 2)
	{
        Pin_S0_L;
        Pin_S1_H;
	}
	if(Channel == 3)
	{
        Pin_S0_H;
        Pin_S1_H;
	}
}
/* Main ---------------------------------------------- */
