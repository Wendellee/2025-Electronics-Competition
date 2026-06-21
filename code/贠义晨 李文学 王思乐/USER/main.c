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
#define LOW_TTL(x)	GPIO_ResetBits(GPIOB,x)
#define HIGH_TTL(x) 	GPIO_SetBits(GPIOB,x)
/* User Variable ------------------------------------- */
uint16_t ADC_Value[10000];
float32_t Output[4096];
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
float Thd(float32_t *Input);
void THD_Ctl_GPIO_Init(void);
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
	Serial_Printf(USART3,"%d\r\n",527);

	THD_Ctl_GPIO_Init();//

	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(50000);
	BSP_ADC1_Init();	
	BSP_ADC1_DMA_Init(10000,ADC_Value);

	//Serial_Printf(USART1,"%d\r\n",527);
	LED_Shine(100);
	
	while(1)
	{
			
		// for(uint16_t i = 0;i<2048;i++)
		// {
		// 	Serial_Printf(USART1,"%d\r,%f\r\n",i,Output[i]);
		// }
		if(Serial_GetRxFlag1() == 1)//串口1接收
		{
			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x01)
			{//不失真
				LOW_TTL(GPIO_Pin_12);
				LOW_TTL(GPIO_Pin_13);
				HIGH_TTL(GPIO_Pin_14);
				LOW_TTL(GPIO_Pin_15);
				LED_Shine(100);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x02)
			{//交越失真
				LOW_TTL(GPIO_Pin_12);
				LOW_TTL(GPIO_Pin_13);
				LOW_TTL(GPIO_Pin_14);
				HIGH_TTL(GPIO_Pin_15);
				LED_Shine(100);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x03)
			{//双向失真
				HIGH_TTL(GPIO_Pin_12);
				LOW_TTL(GPIO_Pin_13);
				LOW_TTL(GPIO_Pin_14);
				LOW_TTL(GPIO_Pin_15);
				LED_Shine(100);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x04)
			{//顶部失真
				LOW_TTL(GPIO_Pin_12);
				HIGH_TTL(GPIO_Pin_13);
				LOW_TTL(GPIO_Pin_14);
				LOW_TTL(GPIO_Pin_15);
				LED_Shine(100);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x05)
			{//底部失真
				LOW_TTL(GPIO_Pin_12);
				LOW_TTL(GPIO_Pin_13);
				LOW_TTL(GPIO_Pin_14);
				LOW_TTL(GPIO_Pin_15);
				LED_Shine(100);
			}
			else{}
		}else{
			cfft_f32_mag(ADC_Value,Output);	
			// printf("x0.val=%d\xff\xff\xff",a);
			Serial_Printf(USART1,"thd.val=%d\xff\xff\xff",(uint16_t)Thd(Output));
			 for(uint16_t i =0;i<200;i++)
 			{
     			//向曲线s0的通道0传输1个数据,add指令不支持跨页面
     			Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",ADC_Value[i]/25);
 			}
		}
	}
}


void THD_Ctl_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_Structure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOB,&GPIO_Structure);
}

float Thd(float32_t *Input)
{
	float thd = 0; 
	uint16_t max_index = 10;
	float32_t max = 0;
	float Uo1,Uo2,Uo3,Uo4,Uo5=0;
	float fz,fm = 0;
	for(uint16_t i = 10;i<2048;i++)
	{
		if((Input[i]/4096)>max)
		{
			max = Input[i]/4096;
			max_index = i;
		}
	}
	Uo1 = max;
	// for(uint16_t i = max_index*2 - 10;i<max_index*2 + 10;i++)
	// {
	// 	if((Input[i]/4096)>Uo2)
	// 	{
	// 		Uo2 = Input[i]/4096;
	// 	}
	// }
	// for(uint16_t i = max_index*3 - 10;i<max_index*3 + 10;i++)
	// {
	// 	if((Input[i]/4096)>Uo3)
	// 	{
	// 		Uo3 = Input[i]/4096;
	// 	}
	// }
	// for(uint16_t i = max_index*4 - 10;i<max_index*4 + 10;i++)
	// {
	// 	if((Input[i]/4096)>Uo4)
	// 	{
	// 		Uo4 = Input[i]/4096;
	// 	}
	// }
	// for(uint16_t i = max_index*5 - 10;i<max_index*5 + 10;i++)
	// {
	// 	if((Input[i]/4096)>Uo5)
	// 	{
	// 		Uo5 = Input[i]/4096;
	// 	}
	// }

	Uo2 = Input[max_index*2]/4096;
	Uo3 = Input[max_index*3]/4096;
	Uo4 = Input[max_index*4]/4096;
	Uo5 = Input[max_index*5]/4096;

	
	// Serial_Printf(USART1,"%f\r,%f\r,%f\r,%f\r,%f\r\n",Uo1,Uo2,Uo3,Uo4,Uo5);
	fz = Uo2*Uo2+Uo3*Uo3+Uo4*Uo4+Uo5*Uo5;
	fz = sqrtf(fz);
	fm = Uo1;

	thd = fz*10000/fm;


	return thd;
}



