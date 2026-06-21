/*
*********************************************************************************************************
*
*	模块名称 : BSP_LWX_FFT
*	文件名称 : BSP_LWX_FFT.c
*	版    本 : V1.0
*	说    明 : 调用DSP库  实现FFT
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ------------------------------------------- */
#include "stm32f4xx.h"                  // Device header
#include "usart.h"
#include "sram.h"

#include "FFTInc.h"
#include "table_fft.h"

#include "arm_math.h"
#include "core_cm4.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
#include "DSP_LWX_FFT.h"
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
struct compx s[MAX_FFT_N];
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/*
*********************************************************************************************************
* 函 数 名: cfft_f32_mag
* 功能说明: 计算幅频
* 形 参：无
* 返 回 值: 无
*********************************************************************************************************
*/
void cfft_f32_mag(uint16_t *Input,float32_t *Output)
{
	uint32_t i;
		/* 计算一批sin，cos系数 */
#if (MAX_FFT_N != 8192) && (MAX_FFT_N != 16384)
			InitTableFFT(MAX_FFT_N);
#endif
			for(i=0; i<MAX_FFT_N; i++)
			{
			/* 波形是由直流分量，500Hz正弦波组成，波形采样率MAX_FFT_N，初始相位60° */
				s[i].real = Input[i];//1 + cos(2*3.1415926f*500*i/MAX_FFT_N + 3.1415926f/3);
				s[i].imag = 0;
			}
			/* MAX_FFT_N点快速FFT */ 
			cfft(s, MAX_FFT_N);
			/* 计算幅频 */ 
			for(i=0; i<MAX_FFT_N; i++)
			{
				arm_sqrt_f32((float32_t)(s[i].real *s[i].real+ s[i].imag*s[i].imag ),&(Output[i])); 
			}
//			/* 串口打印求解的幅频 */
//			for(i=0; i<MAX_FFT_N/2; i+=15)
//			{			
//					//printf("%d\r,%f\r\n",i, s[i].real/4095);
//				//向曲线s0的通道0传输1个数据,add指令不支持跨页面
//				//printf("add s1.id,0,%d\xff\xff\xff",(int)(s[i].real/4095));
//				Serial_Printf(USART3,"add s1.id,0,%d\xff\xff\xff",(int)(s[i].real/4095));
//			}
}


/*
*********************************************************************************************************
* 函 数 名: PowerPhaseRadians_f32
* 功能说明: 求相位
* 形 参：_usFFTPoints 复数个数，每个复数是两个float32_t数值
* _uiCmpValue 比较值，需要求出相位的数值
* 返 回 值: 无
*********************************************************************************************************
*/
void PowerPhaseRadians_f32(uint16_t _usFFTPoints, float32_t _uiCmpValue,float32_t *Input)
{
		float32_t lX, lY;
		uint32_t i;
		float32_t phase;
		float32_t mag;
		for (i=0; i <_usFFTPoints; i++)
		{
				lX= s[i].real; /* 实部 */
				lY= s[i].imag; /* 虚部 */ 
				phase = atan2f(lY, lX); /* atan2求解的结果范围是(-pi, pi], 弧度制 */
				arm_sqrt_f32((float32_t)(lX*lX+ lY*lY), &mag); /* 求模 */
				if(_uiCmpValue > mag)
				{
					Input[i] = 0;//s[i].real = 0;
				}
				else
				{
					Input[i] = phase* 180.0f/3.1415926f;//s[i].real= phase* 180.0f/3.1415926f; /* 将求解的结果由弧度转换为角度 */
				}
		}
}
/*
*********************************************************************************************************
* 函 数 名: cfft_f32_phase
* 功能说明: 计算相频
* 形 参：无
* 返 回 值: 无
*********************************************************************************************************
*/
void cfft_f32_phase(uint16_t *Input,float32_t *Output)
{
	uint32_t i;
	/* 计算一批sin，cos系数 */
#if (MAX_FFT_N != 8192) && (MAX_FFT_N != 16384)
InitTableFFT(MAX_FFT_N);
#endif
		for(i=0; i<MAX_FFT_N; i++)
		{
			/* 波形是由直流分量，500Hz正弦波组成，波形采样率MAX_FFT_N，初始相位60° */
			s[i].real = Input[i];//1 + cos(2*3.1415926f*500*i/MAX_FFT_N + 3.1415926f/3);
			s[i].imag = 0;
		}
		/* MAX_FFT_N点快速FFT */ 
		cfft(s, MAX_FFT_N);
		/* 求相频 */
		PowerPhaseRadians_f32(MAX_FFT_N, 0.5f,Output);
		/* 串口打印求解相频 */
//		for(i=0; i<MAX_FFT_N; i++)
//		{
//		printf("%f\r\n", s[i].real);
//		}
}
/*
* 测量THD
*/
void BSP_THD(float32_t *In,uint16_t  * r_thd)
{

	uint32_t start = 10;
	uint32_t Max_MagIndex = 0;
	float  H1 = 0,H2,H3,H4,H5,H6;//Base mean H1
	double Up,Down,Thd;
	for(uint32_t i = start;i<MAX_FFT_N/2;i++)
	{
		if(In[i] > H1)
		{
			H1 = In[i];
			Max_MagIndex = i;
		}
	}
	for(uint32_t i = Max_MagIndex + 15;i<MAX_FFT_N/2;i++)
	{
		if(In[i] > H2)
		{
			H2 = In[i];	
			start = i;
		}
	}
	for(uint32_t i = start + 15;i<MAX_FFT_N/2;i++)
	{
		if(In[i] > H3)
		{
			H3 = In[i];	
			start = i;
		}
	}
	for(uint32_t i = start + 15;i<MAX_FFT_N/2;i++)
	{
		if(In[i] > H4)
		{
			H4 = In[i];	
			start = i;
		}
	}
	for(uint32_t i = start + 15;i<MAX_FFT_N/2;i++)
	{
		if(In[i] > H5)
		{
			H5 = In[i];	
			start = i;
		}
	}
	for(uint32_t i = start + 15;i<MAX_FFT_N/2;i++)
	{
		if(In[i] > H6)
		{
			H6 = In[i];	
			start = i;
		}
	}

	Up = H2*H2 + H3*H3 + H4*H4 + H5*H5 + H6*H6;
	Up = sqrtf(Up);
	Down = H1;
	Thd = Up*100/Down;
	
	*r_thd = (uint16_t)(Thd*100);

}