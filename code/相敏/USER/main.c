/* Introduce ------------------------------------------------------------------*/
/*
      两路fft采集 显示频域曲线到串口屏   采样率400K
      可开三路fft 
*/
/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"
#include "sram.h"

#include "LED.h"

#include "BSP_LWX_AD.h"
#include "DSP_LWX_FFT.h"
#include "VET6_BSP_USART3.h"

#include "FFTInc.h"

/* Private define ------------------------------------------------------------*/ 
#define M_PI 3.14159265358979323846
#define PI2 6.28318530717959
#define Fre 10000
#define SAMPLE_RATE Fre // 采样率
#define REFERENCE_FREQ 1000.0 // 参考频率

/* Private variables ---------------------------------------------------------*/
double re1[1000];
double re2[1000];
double re = 0;
/* Private function prototypes -----------------------------------------------*/
void Phase_SD(double *InputArray,double Ref_Freq,double Sample_Rate,double *Result_Array);
/* Main ----------------------------------------------------------------------*/


int main(void)
{
	//Serial_Printf(USART3,"");
	delay_init(168);
	uart_init(115200);
	FSMC_SRAM_Init();
	uart3_init(115200);
	LED_Init();
	
	BSP_ADC1_All_SETUP();
	BSP_ADC2_All_SETUP();
  while(1)
	{
		
		//LED_Shine(100);
		        
		//printf("cle s1.id,0\xff\xff\xff");
//		while(0)
//		{
//			Serial_Printf(USART3,"cle s1.id,0\xff\xff\xff");
//			Serial_Printf(USART3,"cle s1.id,1\xff\xff\xff");
//			cfft_f32_mag();
//			cfft_f32_mag1();
//			/* 串口打印求解的幅频 */
//			for(int i=0; i<2048/2; i+=4)
//			{			
//					//printf("%d\r,%f\r\n",i, s[i].real/4095);
//				//向曲线s0的通道0传输1个数据,add指令不支持跨页面
//				//printf("add s1.id,0,%d\xff\xff\xff",(int)(s[i].real/4095));
//				Serial_Printf(USART3,"add s1.id,0,%d\xff\xff\xff",(int)(s[i].real/4095));
//				Serial_Printf(USART3,"add s1.id,1,%d\xff\xff\xff",(int)(s1[i].real/4095));
//			}
//		}
//			for(int i=0; i<2048; i++)
//			{			
//					//printf("%d\r,%f\r\n",i, s[i].real/4095);
//				//向曲线s0的通道0传输1个数据,add指令不支持跨页面
//				//printf("add s1.id,0,%d\xff\xff\xff",(int)(s[i].real/4095));
//				Serial_Printf(USART1,"%d\r,%d\r\n",BSP_G_AD_A,(int)(s[i].real/4095));
//				Serial_Printf(USART1,"%d\r,%d\r\n",BSP_G_AD_B,(int)(s1[i].real/4095));
//			}
			//TIM_Cmd(TIM2,DISABLE);
			Phase_SD(BSP_G_AD_A,1000,10000,re1);
			Phase_SD(BSP_G_AD_B,1000,10000,re2);
			re = re1[999]-re2[999];
			Serial_Printf(USART1,"%lf\r\n",re);
			
//			for (int i = 0;i<2048;i++)
//			{
//				Serial_Printf(USART1,"%lf\r\n",BSP_G_AD_A[i]);
//			}
	}
}



void Phase_SD(double *InputArray,double Ref_Freq,double Sample_Rate,double *Result_Array)
{
	double X0_sum = 0;
	double Y0_sum = 0;
	
	for(int fai_j = 0; fai_j < 1000; fai_j++) {
		double X0wt = InputArray[fai_j] * sin(2 * M_PI * REFERENCE_FREQ * fai_j / SAMPLE_RATE);
		double Y0wt = InputArray[fai_j] * cos(2 * M_PI * REFERENCE_FREQ * fai_j / SAMPLE_RATE);
		X0_sum += X0wt;
		Y0_sum += Y0wt;
		
		double X0_ave = X0_sum / (1 + fai_j);
		double Y0_ave = Y0_sum / (1 + fai_j);
		
		Result_Array[fai_j] = atan2(Y0_ave,X0_ave) * 360 / PI2;
	}
	
}






