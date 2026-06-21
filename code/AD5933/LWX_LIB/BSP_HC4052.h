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
#ifndef __BSP_HC4052_H
#define __BSP_HC4052_H
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */

#define HC4052_GPIO_Port    GPIOE
#define HC4052_S0_GPIO_Pin  GPIO_Pin_12
#define HC4052_S1_GPIO_Pin  GPIO_Pin_13   

#define Pin_S0_L  GPIO_ResetBits(HC4052_GPIO_Port,HC4052_S0_GPIO_Pin)
#define Pin_S0_H  GPIO_SetBits(HC4052_GPIO_Port,HC4052_S0_GPIO_Pin)
#define Pin_S1_L  GPIO_ResetBits(HC4052_GPIO_Port,HC4052_S1_GPIO_Pin)
#define Pin_S1_H  GPIO_SetBits(HC4052_GPIO_Port,HC4052_S1_GPIO_Pin)
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void HC4052_Init(void);
void HC4052_Write(uint16_t Channel);

/* Main ---------------------------------------------- */


#endif








