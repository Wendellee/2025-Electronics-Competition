#ifndef __BSP_LWX_DDS_H
#define __BSP_LWX_DDS_H
/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "math.h"
#include <stdio.h.>
#include <time.h>
#include <stdlib.h>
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
void WaveRand(uint16_t *DAC_Array, uint16_t Size);
void HeartWaveX(uint16_t *DAC_Array,uint16_t Size);
void HeartWaveY(uint16_t *DAC_Array,uint16_t Size);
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
