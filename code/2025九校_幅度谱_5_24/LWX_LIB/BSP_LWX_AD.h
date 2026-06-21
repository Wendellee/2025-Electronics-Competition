#ifndef BSP_LWX_AD
#define BSP_LWX_AD
/*
*********************************************************************************************************
*
*	模块名称 : BSP_LWX_AD
*	文件名称 : BSP_LWX_AD.h
*	版    本 : V1.0
*	说    明 : 控制三路ADC采集  可设置采样率 传入数组大小  数组指针
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ---------------------------- */
#include "stm32f4xx.h"
#include "stdint.h"
/* Define ----------------------------- */

/* Function --------------------------- */
void BSP_ADC1_GPIO_Init(void);
void BSP_ADC2_GPIO_Init(void);
void BSP_ADC3_GPIO_Init(void);

void BSP_ADC_TIM2_Init(uint32_t SampleRate);

void BSP_ADC1_Init(void);
void BSP_ADC2_Init(void);
void BSP_ADC3_Init(void);

void BSP_ADC1_DMA_Init(uint16_t BUFFER_SIZE,uint16_t *Input);
void BSP_ADC2_DMA_Init(uint16_t BUFFER_SIZE,uint16_t *Input);
void BSP_ADC3_DMA_Init(uint16_t BUFFER_SIZE,uint16_t *Input);











#endif


