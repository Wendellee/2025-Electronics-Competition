/* Introduce ----------------------------------------- *
#2024.11.24 运放参数测量
#加入9850 Hc4052 驱动库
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
/* User Define --------------------------------------- */
#define ADCBufferSize  10000
typedef enum{
	CD4052_Channel_1 = 0x01,
	CD4052_Channel_2 = 0x02,
	CD4052_Channel_3 = 0x03
}CD4052_state;

/* User Variable ------------------------------------- */
uint16_t ADC_Conversion_Data[ADCBufferSize];
uint16_t VPP_Data[ADCBufferSize];
float32_t FFT_OutData[4096];
uint16_t g_freq = 0;
uint16_t g_vpp = 0;
uint16_t g_thd = 0;

uint16_t r_ampl1;
uint16_t r_ampl2;
uint16_t r_freq2;
uint16_t r_center_freq;

uint16_t DC_voltage = 500;

uint16_t divd_coe = 2;
uint32_t real_pluse = 0;

extern uint32_t cnt;
extern float CNT;
//-------------------------
extern uint32_t Fre;
//-------------------------
extern double  CH3_Count;				//全局变量，用于计数
extern double  CH4_Count;				//全局变量，用于计数

/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
double Vpp(uint16_t *In);
void Find_Waveitem(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_ampl1,uint16_t * r_ampl2,uint16_t * r_freq2,uint16_t * r_center_freq);
/* Main ---------------------------------------------- */
int main(void)
{
	//Serial_Printf(USART3,"");
	delay_init(168);
	//FSMC_SRAM_Init();
	LED_Init();
	BSP_uart_init(115200);
	BSP_uart3_init(115200);
	//BSP_MULTI_ADC3_Init();
//	//Uart demo
	//Serial_Printf(USART3,"%d\r\n",527);
	HC4052_Init();
	
	BSP_ADC2_GPIO_Init();
	BSP_ADC_TIM2_Init(25000);
	BSP_ADC2_Init();
	BSP_ADC2_DMA_Init(ADCBufferSize,ADC_Conversion_Data);
	
	DC1_Init();
	DC1_Set(DC_voltage);
	
	InitADF4002();
	RDivideTest(divd_coe);
	NDivideTest(divd_coe);
	
	//Freq_TIM_Init();
	
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)	//如果UART1接收到数据包
		{
			if(Serial_RxPacket1[1] == CD4052_Channel_1)//方波
			{
				HC4052_Write(1);
			}
			else if(Serial_RxPacket1[1] == CD4052_Channel_2)//三角波
			{
				HC4052_Write(0);
			}
			else if(Serial_RxPacket1[1] == CD4052_Channel_3)//正弦波
			{
				HC4052_Write(2);
			}
			else if(Serial_RxPacket1[1] == 0x09)//VCA810
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				DC_voltage = HexArrayToDecimal(hexArray1);
				DC1_Set(DC_voltage);
			}
		}
		else //发送数据
		{
//			if(Fre >= 20000)
//			{
//				divd_coe = 500;
//				RDivideTest(divd_coe);
//				NDivideTest(divd_coe);
//			}else{
//				divd_coe = 2;
//				RDivideTest(divd_coe);
//				NDivideTest(divd_coe);
//			}
//			
//			real_pluse = Fre*divd_coe;
			cfft_f32_mag(ADC_Conversion_Data,FFT_OutData);
			BSP_THD(FFT_OutData,&g_thd);
			Find_Waveitem(FFT_OutData,&g_freq,&r_ampl1,&r_ampl2,&r_freq2,&r_center_freq);
			g_vpp = Vpp(ADC_Conversion_Data)*3300/4096;
			//Serial_Printf(USART1,"t5.txt=\"正弦波\"\xff\xff\xff");
			Serial_Printf(USART1,"vpp.val=%d\xff\xff\xff",g_vpp);
			Serial_Printf(USART1,"freq.val=%d\xff\xff\xff",g_freq);
			Serial_Printf(USART1,"pluse.val=%d\xff\xff\xff",real_pluse);
			Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",g_thd);
			if(g_thd > 100 && g_thd < 1000)
			{
				Serial_Printf(USART1,"t5.txt=\"正弦波\"\xff\xff\xff");
			}
			else if(g_thd > 1000 && g_thd < 2000)
			{
				Serial_Printf(USART1,"t5.txt=\"三角波\"\xff\xff\xff");
			}
			else if(g_thd > 2000 && g_thd < 5000)
			{
				Serial_Printf(USART1,"t5.txt=\"方波\"\xff\xff\xff");
			}
			Serial_Printf(USART1,"cle s0.id,0\xff\xff\xff");
			Serial_Printf(USART1,"cle s0.id,1\xff\xff\xff");
			for(uint16_t i = 0;i<460;i++)
			{
				Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(ADC_Conversion_Data[i]/30));
				Serial_Printf(USART1,"add s0.id,1,%d\xff\xff\xff",(int)(FFT_OutData[i*4]/4096));
			}
			delay_ms(500);
			
		}
		if (Serial_GetRxFlag3() == 1)	//如果UART3接收到数据包
		{
			
		}
			
	}
}

void Find_Waveitem(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_ampl1,uint16_t * r_ampl2,uint16_t * r_freq2,uint16_t * r_center_freq)
{
	float32_t Input[MAX_FFT_N];
	double t_freq1 = 0;
	double t_ampl1 = 0;
	double t_freq2 = 0;
	double t_ampl2 = 0;
	for(uint16_t i = 0;i<MAX_FFT_N;i++)
	{
		Input[i] = FFT_data[i]/2048;
	}
	//U1 Freq and ampl
	for(uint16_t i = 4;i<MAX_FFT_N/2-1;i++)
	{
		if(Input[i] > t_ampl1 && Input[i] > 100)
		{
			t_ampl1 = Input[i];
			t_freq1 = i;
		}
	}
	//清零
	for(uint16_t i = t_freq1 - 2;i<t_freq1 + 2;i++)
	{
		Input[i] = 0;
	}
	//U2 Freq and ampl
	
	for(uint16_t i = 4;i<MAX_FFT_N/2-1;i++)
	{
		if(Input[i] > t_ampl2 && Input[i] > 100)
		{
			t_ampl2 = Input[i];
			t_freq2 = i;
		}
	}
	
	
	*r_freq1 = (uint16_t)(t_freq1*6.103515);
	*r_freq2 = (uint16_t)(t_freq2*6.103515);
	*r_ampl1 = (uint16_t)(t_ampl1*3.350083752);
	*r_ampl2 = (uint16_t)(t_ampl2*3.350083752);
	if((t_freq2*6.103515) > (t_freq1*6.103515))
	{
		*r_center_freq = (t_freq2*6.103515);
	}
	else
	{
		*r_center_freq = (t_freq1*6.103515);
	}
	//*r_center_freq = (uint16_t)(t_freq2+t_freq1)*6.103515625;
}

double Vpp(uint16_t *In)
{
	double Max = 0;
	double Min = 10000;
	for(uint16_t i = 0;i<ADCBufferSize;i++)
	{
		if(In[i]>Max)
		{
			Max = In[i];
		}
		if(In[i]<Min)
		{
			Min = In[i];
		}
	}
	return Max - Min;
}




