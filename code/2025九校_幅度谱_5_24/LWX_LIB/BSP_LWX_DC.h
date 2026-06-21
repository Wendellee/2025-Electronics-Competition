#ifndef __BSP_LWX_DC_H
#define __BSP_LWX_DC_H
/*
*********************************************************************************************************
*
*	模块名称 : BSP_LWX_DC
*	文件名称 : BSP_LWX_DC.h
*	版    本 : V1.0
*	说    明 : DC软件触发输出直流电压
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void DC1_Init(void);
void DC2_Init(void);
void DC12_Init(void);
void DC1_Set(uint16_t Voltage);
void DC2_Set(uint16_t Voltage);
void DC12_Set(uint16_t Voltage1,uint16_t Voltage2);
/* Main ---------------------------------------------- 
	DC12_Init();
	DC12_Set(1000,2000);
	
	DC1_Init();
	DC2_Init();
	DC1_Set();
	DC2_Set();
*/








#endif
