/* Introduce ----------------------------------------- *
	ZGT6初始化代码
	包含DSP库
	可用延时操作
	包含SRAM
	三路FFT采集分析
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"
#include "sram.h"
#include "FFTInc.h"
/* User Temp Include --------------------------------- */
#include "LED.h"
/* LWX BSP Driver Lib -------------------------------- */
#include "BSP_LWX_LIB.h"
/* Private define ------------------------------------------------------------*/ 
#define M_PI 3.14159265358979323846
#define PI2 6.28318530717959
#define Fre 100000
#define SAMPLE_RATE Fre // 采样率
#define REFERENCE_FREQ 1000.0 // 参考频率

/* Private variables ---------------------------------------------------------*/
uint16_t BSP_G_AD_A[1000];
uint16_t BSP_G_AD_B[1000];
double re1[1000];
double re2[1000];
double re = 0;
/* Private function prototypes -----------------------------------------------*/
void Phase_SD(uint16_t *InputArray,double Ref_Freq,double Sample_Rate,double *Result_Array);
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/* Main ---------------------------------------------- */
int main(void)
{
	//Serial_Printf(USART3,"");
	delay_init(168);
	FSMC_SRAM_Init();
	LED_Init();
	BSP_uart_init(115200);
	BSP_uart3_init(115200);
	//BSP_MULTI_ADC3_Init();
//	//Uart demo
	//Serial_Printf(USART3,"%d\r\n",527);  
	BSP_ADC_TIM2_Init(100000);
	
	BSP_ADC1_GPIO_Init();
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(1000,BSP_G_AD_A);
	
	BSP_ADC2_GPIO_Init();
	BSP_ADC2_Init();
	BSP_ADC2_DMA_Init(1000,BSP_G_AD_B);
//	
//	BSP_ADC3_GPIO_Init();
//	BSP_ADC3_Init();
//	BSP_ADC3_DMA_Init(10000,ADC3_DATA);
	
	//12->OK
	//13->NO
	//23->OK
	while(1)
	{
//		for(uint16_t i = 0;i<10000;i++)
//		{
//			Serial_Printf(USART1,"%d\r,%d\r,%d\r\n",ADC1_DATA[i],ADC2_DATA[i],ADC3_DATA[i]);
//		}
		//Serial_Printf(USART1,"%d\r\n",527);
			Phase_SD(BSP_G_AD_A,1000,10000,re1);
			Phase_SD(BSP_G_AD_B,1000,10000,re2);
			re = re1[999]-re2[999];
		for(uint16_t i = 0;i<1000;i++)
		{
			Serial_Printf(USART1,"%d\r,%d\r,%lf\r\n",BSP_G_AD_A[i],BSP_G_AD_B[i],re);
		}
		
	}
}


void Phase_SD(uint16_t *InputArray,double Ref_Freq,double Sample_Rate,double *Result_Array)
{
	double X0_sum = 0;
	double Y0_sum = 0;
	
	for(int fai_j = 0; fai_j < 1000; fai_j++)
	{
		double X0wt = (double)InputArray[fai_j] * sin(2 * M_PI * REFERENCE_FREQ * fai_j / SAMPLE_RATE);
		double Y0wt = (double)InputArray[fai_j] * cos(2 * M_PI * REFERENCE_FREQ * fai_j / SAMPLE_RATE);
		X0_sum += X0wt;
		Y0_sum += Y0wt;
		
		double X0_ave = X0_sum / (1 + fai_j);
		double Y0_ave = Y0_sum / (1 + fai_j);
		
		Result_Array[fai_j] = atan2(Y0_ave,X0_ave) * 360 / PI2;
	}
	
}


