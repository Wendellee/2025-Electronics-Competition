/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
#ifndef __BSP_CD4051_H
#define __BSP_CD4051_H
/* Include ------------------------------------------- */
#include "stm32f10x.h"                 // Device header
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
#define Pin_A_L  GPIO_ResetBits(GPIOC,GPIO_Pin_7)
#define Pin_A_H  GPIO_SetBits(GPIOC,GPIO_Pin_7)
#define Pin_B_L  GPIO_ResetBits(GPIOC,GPIO_Pin_8)
#define Pin_B_H  GPIO_SetBits(GPIOC,GPIO_Pin_8)
#define Pin_C_L  GPIO_ResetBits(GPIOC,GPIO_Pin_9)
#define Pin_C_H  GPIO_SetBits(GPIOC,GPIO_Pin_9)
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void CD4051_Init(void);
void CD4051_Write(uint16_t Channel);
/* Main ---------------------------------------------- */











#endif


