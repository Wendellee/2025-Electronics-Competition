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
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
uint16_t DAC_out[30000];
uint16_t DAC_out1[30000];
uint16_t Freq = 10000;
uint16_t Ampl = 2000;
uint8_t Flag = 0;
uint16_t R = 16000;   
uint16_t sweep_freq = 1000;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void Sweep(void);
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
	UserDAC1_Init(DAC_out);
	UserDAC2_Init(DAC_out1);
	Wave_Squ(DAC_out,30000,1000,0,Freq,50,0);
	Wave_Sin(DAC_out1,30000,Ampl,0,Freq,50,0);
	
	HC595_GPIO_Config();
	calculate_Resistance(R);
	
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x04)//方波
			{
				Wave_Squ(DAC_out,30000,1000,0,Freq,50,0);
				Wave_Sin(DAC_out1,30000,Ampl,0,Freq,50,0);
				Flag = 0;
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x03)//正弦波
			{
				Wave_Squ(DAC_out,30000,1000,0,Freq,50,0);
				Wave_Sin(DAC_out1,30000,Ampl,0,Freq,50,0);
				Flag = 1;
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x01)//频率
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				Freq = HexArrayToDecimal(hexArray1);
				Wave_Squ(DAC_out,30000,1000,0,Freq,50,0);
				Wave_Sin(DAC_out1,30000,Ampl,0,Freq,50,0);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x02)//峰峰值
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				Ampl = HexArrayToDecimal(hexArray1);
				R = 1050000/ Ampl;
				calculate_Resistance(R);
				Wave_Sin(DAC_out1,30000,Ampl,0,Freq,50,0);
			}
		}
	}
}



