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
#define ADCBufferSize  1000
#define SR_ADCBufferSize  10000
typedef enum{
	Output_Freq = 0x01,
	Output_Ampl = 0x02,
	AnlaogSwitch_CH1 = 0x03,
	AnlaogSwitch_CH3 = 0x04,
	VCA810_DC_Control = 0x05,
	Start_Test_Check = 0x06
}HMI_state;
typedef enum{
	Start_Flag = 4,
	GBW_Flag = 5,
	SR_Flag = 6,
	PS_Flag = 7,
	End_Flag = 8
}Test_Flag_State;
/* User Variable ------------------------------------- */
uint32_t AD9850_Freq = 500000;
uint16_t VCA_Control_DC = 500;

double GBW = 0;
double SR = 0;
double PS = 0;

uint8_t Test_Flag = 0;

uint32_t G_ADC_SampleRate = 100000; 
uint16_t ADC_Result[ADCBufferSize];

//GBW
double Present_Vpp = 0;
double Last_Vpp = 0;
uint8_t Test_Vpp_Flag = 0;

double Ps_ADC_Value = 0;
double R = 51.2;
//SR
uint16_t SR_ADC_Result[SR_ADCBufferSize];
float32_t SR_FFT_Data[MAX_FFT_N];
double thd = 0;
uint16_t Test_THD_Flag = 0;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
double Vpp(uint16_t *In);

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
	//DDS 9850 Initial
	Init_AD9850();
	AD9850_Write_Serial(0x00,AD9850_Freq);

	HC4052_Init();
	HC4052_Write(1);
	//VCA810_Control_DC
	DC1_Init();
	DC1_Set(VCA_Control_DC);
	//AD AC Initial
	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(G_ADC_SampleRate);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(ADCBufferSize,ADC_Result);
	//AD DC PS 
	// BSP_MULTI_ADC2_Init();
	//AD AC Initial
	BSP_ADC2_GPIO_Init();
	BSP_ADC2_Init();
	BSP_ADC2_DMA_Init(SR_ADCBufferSize,SR_ADC_Result);
	
	while(1)
	{
		if(Test_Flag == Start_Flag)
		{
			if(Test_Vpp_Flag == 0)//Only Once
			{
				VCA_Control_DC = 500;
				DC1_Set(VCA_Control_DC);
				HC4052_Write(1);
				Last_Vpp = Vpp(ADC_Result);
				Test_Vpp_Flag = 1;
			}
			if(Test_Vpp_Flag == 1)
			{
				AD9850_Freq += 10000;
				AD9850_Write_Serial(0x00,AD9850_Freq);
				Present_Vpp = Vpp(ADC_Result);
			}
			if(Present_Vpp/Last_Vpp <= 0.847)//
			{
				GBW = (double)AD9850_Freq/1000000;
				//GBW = 1.23;
				Serial_Printf(USART1,"GBW.txt=\"%.3fMhz\"\xff\xff\xff",GBW);
				Test_Flag = SR_Flag;
			}
		}
		if(Test_Flag == SR_Flag)
		{
			if(Test_THD_Flag == 0)
			{
				HC4052_Write(3);
				AD9850_Freq = 1000;
				AD9850_Write_Serial(0x00,AD9850_Freq);
				thd = 0.17;
				delay_ms(100);
				Test_THD_Flag = 1;
			}
			if(Test_THD_Flag == 1)
			{
				AD9850_Freq += 1000;
				AD9850_Write_Serial(0x00,AD9850_Freq);
				delay_ms(1000);
				cfft_f32_mag(SR_ADC_Result,SR_FFT_Data);
				thd = BSP_THD(SR_FFT_Data);
			}
			//THD
			// for(uint16_t i= 0;i<10000;i++)
			// {
			// 	Serial_Printf(USART3,"%d\r\n",SR_ADC_Result[i]);
			// }
			
//			for(uint16_t i = 0;i<MAX_FFT_N/2;i++)
//			{
//				Serial_Printf(USART3,"%d\r,%d\r\n",(int)(SR_FFT_Data[i]/4095),i);
//			}
			//Serial_Printf(USART1,"%d\r,%d\r,%d\r\n",(int)(data[i]/4095),Max,i);
			
			//Serial_Printf(USART1,"SR.txt=\"thd = %.2f\"\xff\xff\xff",thd);
			
			//SR = 5.66;
			// Serial_Printf(USART1,"SR.txt=\"%.2fV/us\"\xff\xff\xff",SR);
			if(thd > 5.00)
			{
				SR = 8.02*AD9850_Freq*6.28/1000000;
				
				Serial_Printf(USART1,"SR.txt=\"%.2fV/us\"\xff\xff\xff",SR);
				Test_Flag = PS_Flag;
			}
		}
		if(Test_Flag == PS_Flag)
		{
			BSP_MULTI_ADC3_Init();//Ch11 PC1
			delay_ms(500);
			Ps_ADC_Value = Get_AD3_Average(11,10);
			PS = Ps_ADC_Value*3300/4095 / R * 24;
			//PS = 113.56;
			Serial_Printf(USART1,"PS.txt=\"%.2fmW\"\xff\xff\xff",PS);
			Test_Flag = PS_Flag;
		}
		if (Serial_GetRxFlag3() == 1)	//如果UART3接收到数据包
		{		
		}
		if(Serial_GetRxFlag1() == 1)	//如果UART1接收到数据包
		{
			if(Serial_RxPacket1[1] == Output_Freq)
			{
				LED_Shine(100);
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				AD9850_Freq = HexArrayToDecimal(hexArray1);
				AD9850_Write_Serial(0x00,AD9850_Freq);
				LED_Shine(50);
			}
			if(Serial_RxPacket1[1] == Output_Ampl)	
			{
				
			}
			if(Serial_RxPacket1[1] == AnlaogSwitch_CH1)	
			{
				HC4052_Write(1);
			}
			if(Serial_RxPacket1[1] == AnlaogSwitch_CH3)	
			{
				HC4052_Write(3);
			}
			if(Serial_RxPacket1[1] == VCA810_DC_Control)	
			{
				LED_Shine(100);
				unsigned char hexArray1[4]={Serial_RxPacket3[5],Serial_RxPacket3[4],Serial_RxPacket3[3],Serial_RxPacket3[2]};
				VCA_Control_DC = HexArrayToDecimal(hexArray1);
				DC1_Set(VCA_Control_DC);
				LED_Shine(50);
			}
			if(Serial_RxPacket1[1] == Start_Test_Check)	
			{
				Test_Flag = Start_Flag;//开始测量
				Serial_Printf(USART1,"GBW.txt=\"Loading\"\xff\xff\xff",GBW);
				Serial_Printf(USART1,"SR.txt=\"Loading\"\xff\xff\xff",SR);
				Serial_Printf(USART1,"PS.txt=\"Loading\"\xff\xff\xff",PS);
			}

		}
		//Serial_Printf(USART1,"%d\r\n",527);
		LED_Shine(500);
		
	}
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




