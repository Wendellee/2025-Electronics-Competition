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

uint16_t AD_In[10000];
float32_t FFT_Out[MAX_FFT_N];
double Signal_Ampl = 0;
uint16_t carrier_ampl =0;
uint8_t FreqPoint_Num = 0;
uint16_t carrier_index_extern = 0;
double FreqDiff = 0;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void AD9959_All_Init(void);
double Mod_Signal_Ampl(float32_t *FFT_Out,uint16_t * carrier_ampl,uint16_t * carrier_index_extern,double *FreqDiff);
uint8_t JudgeWave(float32_t *FFT_Out);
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
	delay_ms(500);//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。
	AD9959_All_Init();
	
	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(40000);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(10000,AD_In);
	
	
	while(1)
	{
		cfft_f32_mag(AD_In,FFT_Out);
		
//		FreqPoint_Num = JudgeWave(FFT_Out);
//		Serial_Printf(USART1,"n1.val=%d\xff\xff\xff",FreqPoint_Num);
//		if(FreqPoint_Num < 3)
//		{
//			Serial_Printf(USART1,"t4.txt=\"未知\"\xff\xff\xff");
//		}
//		else if(FreqPoint_Num >= 3 && FreqPoint_Num <= 5)
//		{
//			Serial_Printf(USART1,"t4.txt=\"AM信号\"\xff\xff\xff");
//		}
//		else if(FreqPoint_Num > 5)
//		{
//			Serial_Printf(USART1,"t4.txt=\"FM信号\"\xff\xff\xff");
//		}
		for(int i=carrier_index_extern-240;i<carrier_index_extern+240;i++)
		{
			//printf("%d\r,%f\r\n",i, s[i].real/4095);
			//向曲线s0的通道0传输1个数据,add指令不支持跨页面
			//printf("add s1.id,0,%d\xff\xff\xff",(int)(s[i].real/4095));
			Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(FFT_Out[i]/4096));
			//Serial_Printf(USART1,"add s0.id,1,%d\xff\xff\xff",i/4);
			//Serial_Printf(USART1,"%d\r,%d\r,%d\r\n",(int)(FFT_Out[i]/4096),(int)Signal_Ampl,i);
			//Serial_Printf(USART3,"add s1.id,1,%d\xff\xff\xff",(int)(s1[i].real/4095));
		}
		delay_ms(500);
		Serial_Printf(USART1,"cle s0.id,0\xff\xff\xff");
		Serial_Printf(USART1,"cle s0.id,1\xff\xff\xff");
		FreqPoint_Num = JudgeWave(FFT_Out);
		Signal_Ampl = Mod_Signal_Ampl(FFT_Out,&carrier_ampl,&carrier_index_extern,&FreqDiff);
		if(FreqPoint_Num < 3)
		{
			Serial_Printf(USART1,"t4.txt=\"未知\"\xff\xff\xff");
		}
		else if(FreqPoint_Num >= 3 && FreqPoint_Num < 5)
		{
			Serial_Printf(USART1,"t4.txt=\"AM信号\"\xff\xff\xff");
		}
		else if(FreqPoint_Num > 5)
		{
			Serial_Printf(USART1,"t4.txt=\"FM信号\"\xff\xff\xff");
		}
		Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(uint32_t)(2.48/Signal_Ampl*10000));
		Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",(uint32_t)(FreqDiff*9.765625));
		//Serial_Printf(USART1,"%d\r\n",527);
		//LED_Shine(100);
		
	}
}


void AD9959_All_Init(void)
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	//AD9959_Set_Fre(CH1, 9990000);//SD载波	//设置通道0频率100000Hz
	AD9959_Set_Fre(CH0, 9990000);//SD调制	//设置通道1频率100000Hz
	//AD9959_Set_Fre(CH2, 9990000);//SM载波	//设置通道2频率100000Hz
	//AD9959_Set_Fre(CH3, 9990000);//SM调制	//设置通道3频率100000Hz
		
	//AD9959_Set_Amp(CH1, 1023);//SD载波 			//设置通道0幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH0, 1023);//SD调制 			//设置通道1幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH2, 1023);//(uint32_t)(Input_Ampl*1023/536));//SM载波			//设置通道2幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH3, 1023);//(uint32_t)(Input_Ampl*1023/536));//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。));//SM调制 			//设置通道3幅度控制值1023，范围0~1023

	//AD9959_Set_Phase(CH1, 0);//SD载波			//设置通道0相位控制值0(0度)，范围0~16383
	AD9959_Set_Phase(CH0, 0);//SD调制			//设置通道1相位控制值4096(90度)，范围0~16383
	//AD9959_Set_Phase(CH2, 0);//SM载波			//设置通道2相位控制值8192(180度)，范围0~16383.
	//AD9959_Set_Phase(CH3, 0);//SM调制	//设置通道3相位控制值12288(270度)，范围0~16383
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
}

double Mod_Signal_Ampl(float32_t *FFT_Out,uint16_t * carrier_ampl,uint16_t * carrier_index_extern,double *FreqDiff)
{
	float32_t Input[MAX_FFT_N];
	double Carrier = 0,ModSignal1 = 0,ModSignal2 = 0;
	uint16_t carrier_index = 0,modsignal1_index = 0;
	for(uint16_t i = 0;i<4096;i++)
	{
		Input[i] = FFT_Out[i];
	}
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Input[i]/4096 > Carrier)
		{
			Carrier = Input[i]/4096;//Max_Carrier_ampl
			*carrier_ampl = Input[i]/4096;
			carrier_index = i;
			*carrier_index_extern = i;
		}
	}
	for(uint16_t i = carrier_index - 5 ;i<carrier_index + 5;i++)
	{
		Input[i] = 0;
	}
	//Input[carrier_index] = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Input[i]/4096 > ModSignal1)
		{
			ModSignal1 = Input[i]/4096;//Max_Carrier_ampl
			modsignal1_index = i;
		}
	}
	
	//频点下标差
	if(carrier_index>modsignal1_index)
	{
		*FreqDiff = carrier_index-modsignal1_index;
	}else{
		*FreqDiff = modsignal1_index-carrier_index;
	}
	
	for(uint16_t i = modsignal1_index - 5 ;i<modsignal1_index + 5;i++)
	{
		Input[i] = 0;
	}
	//Input[modsignal1_index] = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Input[i]/4096 > ModSignal2)
		{
			ModSignal2 = Input[i]/4096;//Max_Carrier_ampl
		}
	}
	
	return Carrier/((ModSignal2+ModSignal1)/2);
}
uint8_t JudgeWave(float32_t *FFT_Out)
{
	uint8_t FreqPoint = 0;
	double max = 0;
	uint16_t max_index = 0;
	float32_t Input[MAX_FFT_N];
	for(uint16_t i = 0;i<4096;i++)
	{
		Input[i] = FFT_Out[i];
	}
	do
	{
		max = 0;
		max_index = 0;
		for(uint16_t i = 10;i<4096/2;i++)
		{
			if(Input[i]/4096>max)
			{
				max = Input[i]/4096;
				max_index = i;
			}
		}
		for(uint16_t i = max_index-8;i<max_index+8;i++)
		{
			Input[i] = 0;
		}
		FreqPoint += 1;
	}while(!(max<6));
	
	return FreqPoint-1;
}


