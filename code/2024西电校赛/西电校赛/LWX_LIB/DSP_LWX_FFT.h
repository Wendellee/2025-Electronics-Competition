#ifndef __DSP_LWX_FFT
#define __DSP_LWX_FFT
/*
*********************************************************************************************************
*
*	ģ������ : BSP_LWX_FFT
*	�ļ����� : BSP_LWX_FFT.h
*	��    �� : V1.0
*	˵    �� : ����DSP��  ʵ��FFT
*	�޸ļ�¼ :
*		�汾��  ����         ����
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
#include "stm32f4xx.h"                  // Device header

//#include "arm_math.h"
//#include "core_cm4.h"

//#include "FFTInc.h"
//#include "table_fft.h"
//--------------------------

#define MAX_FFT_N 4096

extern struct compx s[MAX_FFT_N];

void cfft_f32_mag(uint16_t *Input,float32_t *Output);
void PowerPhaseRadians_f32(uint16_t _usFFTPoints, float32_t _uiCmpValue,float32_t *Input);
void cfft_f32_phase(uint16_t *Input,float32_t *Output);

//void PowerPhaseRadians_f32(uint16_t _usFFTPoints, float _uiCmpValue);
//void cfft_f32_phase(void);

//--------------------------
//User Function 
void BSP_THD(float32_t *In,uint16_t * r_thd);


#endif


