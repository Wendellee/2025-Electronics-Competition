#ifndef __BSP_LWX_DDS_H
#define __BSP_LWX_DDS_H
/*
*********************************************************************************************************
*
*	模块名称 : BSP_LWX_DDS
*	文件名称 : BSP_LWX_DDS.h
*	版    本 : V1.0  
*	说    明 : 双路DAC输出 正弦波 方波 三角波 100K
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "math.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void BSP_DAC_GPIO_Init(void);
void BSP_DAC_TIM7_Init(uint32_t DAC_ArrayLength);
void BSP_DAC1_Init(void);
void BSP_DAC2_Init(void);
void BSP_DAC1_DMA_Init(uint16_t Size,uint16_t *DAC1_Array);
void BSP_DAC2_DMA_Init(uint16_t Size,uint16_t *DAC2_Array);
void Wave_Sin(uint16_t *DAC_Array,uint16_t Size,uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase);
void Wave_Squ(uint16_t *DAC_Array,uint16_t Size,uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase);
void Wave_Tri(uint16_t *DAC_Array,uint16_t Size,uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase);

void UserDAC1_Init(uint16_t *Input);
void UserDAC2_Init(uint16_t *Input);

/* Main ---------------------------------------------- 
	UserDAC1_Init(test);
	UserDAC2_Init(test1);
	
	Wave_Sin(test,30000,3000,100,1000,50,0);
	Wave_Sin(test1,30000,3000,100,1000,50,0);
	delay_ms(5000);
	Wave_Squ(test,30000,3000,100,1000,50,0);
	Wave_Squ(test1,30000,3000,100,1000,50,0);
	delay_ms(5000);
	Wave_Tri(test,30000,3000,100,1000,50,0);
	Wave_Tri(test1,30000,3000,100,1000,50,0);
	delay_ms(5000);
*/











#endif
