#ifndef BSP_LWX_AD
#define BSP_LWX_AD
/*
*********************************************************************************************************
*
*	ģ������ : BSP_LWX_AD
*	�ļ����� : BSP_LWX_AD.h
*	��    �� : V1.0
*	˵    �� : ������·ADC�ɼ�  �����ò����� ���������С  ����ָ��
*	�޸ļ�¼ :
*		�汾��  ����         ����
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


