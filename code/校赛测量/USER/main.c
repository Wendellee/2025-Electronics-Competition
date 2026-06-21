/* Introduce ---------------------------------------- *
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
#include <stdio.h>
/* User Temp Include --------------------------------- */
#include "LED.h"
/* LWX BSP Driver Lib -------------------------------- */
#include "BSP_LWX_LIB.h"
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
uint16_t User_adc[20000];
float32_t FFT_data[MAX_FFT_N];
uint16_t g_ampl,g_freq;
uint32_t freq1,freq2,freq3,freq4,freq5;
float g_thd = 0.0;
uint16_t g_index = 0;
uint8_t filter_item = 0;
uint8_t freqpoint_num=0;


uint16_t freq_ampl_ad[480];
uint16_t t_ad[480];
uint16_t sweep_freq = 10;
double max_ampl = 0;
uint16_t ref_ampl = 0;
uint16_t max_ampl_index = 0;
uint16_t low_freq = 0;
uint16_t high_freq = 0;
uint8_t low_find_ok = 0;
uint16_t rt_ad = 0;
uint16_t t_i = 0;

uint8_t uart_flag = 0;

uint16_t g_max = 0;
uint16_t g_min = 5000;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void Find_freq_ampl(float32_t *Input,uint16_t * r_ampl,uint16_t * r_freq,uint16_t * maxmag_index);
void Judge_freqpoint_area(float32_t * Input,uint8_t * r_filter);
uint8_t JudgeWave(float32_t *FFT_Out);
//void Find_freq_ampl_mult(float32_t *Data,uint16_t * r_ampl,uint32_t * r_freq1,uint32_t * r_freq2,uint32_t * r_freq3,uint32_t * r_freq4,uint32_t * r_freq5);
void Find_freq_ampl_mult(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq1,uint32_t * r_freq2,uint32_t * r_freq3,uint32_t * r_freq4,uint32_t * r_freq5);
void Sweep(void);
void AD9959_All_Init(void);
void AmplFreq_thread(void);//62.5;
void Back_thread(void);
void SingleFreq_thread(void);
void main_thread(void);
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
	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(200000);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(20000,User_adc);
	
	BSP_MULTI_ADC2_Init();
	
	AD9959_All_Init();
	
	
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x01)//扫频
			{
				uart_flag = 1;
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x02)//点频
			{
				uart_flag = 2;
			}
			else
			{
				uart_flag = 0;
			}
		}
		if(uart_flag == 1)//扫频
		{
			Serial_Printf(USART1,"t4.txt=\"未知\"\xff\xff\xff");
			if(sweep_freq >= 30000)
			{
				sweep_freq = 10;
			}
			for(uint16_t i = 0;i<480;i++)
			{
				sweep_freq += 62.5;
				AD9959_Set_Fre(CH0, sweep_freq);
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
				delay_ms(2);
				freq_ampl_ad[i] = Get_AD2_Average(ADC_Channel_8,5);
			}
			max_ampl = 0;
			low_find_ok = 0;
			for(uint16_t i = 0;i<480;i++)
			{
				if(max_ampl<freq_ampl_ad[i])
				{
					max_ampl = freq_ampl_ad[i];
					max_ampl_index = i;
				}
				t_ad[i] = freq_ampl_ad[i];
			}
			for(uint16_t i = 0;i<480;i++)
			{
				if(t_ad[i] >= (uint32_t)(max_ampl*0.707-30) && t_ad[i] <= (uint32_t)(max_ampl*0.707+30) && low_find_ok == 0)
				{
					low_freq = i*62.5;
					t_i = i;
					Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",(uint32_t)low_freq);
					low_find_ok = 1;
					break;
				}
			}
			for(uint16_t i = t_i+7;i<480;i++)
			{
				if(t_ad[i] >= (uint32_t)(max_ampl*0.707-30) && t_ad[i] <= (uint32_t)(max_ampl*0.707+30) && low_find_ok == 1)
				{
					high_freq = i*62.5;
					Serial_Printf(USART1,"x2.val=%d\xff\xff\xff",(uint32_t)high_freq);
					break;
				}
			}
			
			for(uint16_t i = 0;i<480;i++)
			{
				//向曲线s0的通道0传输1个数据,add指令不支持跨页面
				Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(uint32_t)freq_ampl_ad[i]*160/4095);
				Serial_Printf(USART1,"add s0.id,1,%d\xff\xff\xff",(uint32_t)(max_ampl*0.707*160/4095));
				
		//		Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",ref_ampl*1000);
		//		Serial_Printf(USART1,"x2.val=%d\xff\xff\xff",(uint32_t)max_ampl*1000);
			}
			uart_flag = 0;
		}
		else if(uart_flag == 2)
		{
			//filter_item = 0;
			//点频-----------------------------
			cfft_f32_mag(User_adc,FFT_data);
			//Find_freq_ampl_mult(FFT_data,&g_ampl,&freq1,&freq2,&freq3,&freq4,&freq5);
			Judge_freqpoint_area(FFT_data,&filter_item);
			//Find_freq_ampl(FFT_data,&g_ampl,&g_freq,&g_index);
			//Judge_freqpoint_area(FFT_data,&filter_item);
			//filter_item = JudgeWave(FFT_data);
			//---------------------------------
//////			if(filter_item == 3)
//////			{
//////				Serial_Printf(USART1,"t4.txt=\"C滤波器\"\xff\xff\xff");
//////			}else if(filter_item == 1)
//////			{
//////				Serial_Printf(USART1,"t4.txt=\"A滤波器\"\xff\xff\xff");
//////			}
//////			if(filter_item == 2)
//////			{
//////				Serial_Printf(USART1,"t4.txt=\"B滤波器\"\xff\xff\xff");
//////			}
//////			
//////			if(filter_item == 0)
//////			{
//////				Serial_Printf(USART1,"t4.txt=\"C滤波器\"\xff\xff\xff");
//////			}
			//---------------------------------
			g_max = 0;
			g_min =100000;
			for(uint16_t i = 0;i<20000;i++)
			{
				if(User_adc[i] > g_max)
				{
					g_max = User_adc[i];
				}
				if(User_adc[i] < g_min)
				{
					g_min = User_adc[i];
				}
			}
						
			g_ampl = g_max - g_min; 
			
			//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(uint32_t)((double)g_ampl*4.79927));
			
			//uart_flag = 0;
		}
		//filter_item = 0;
//		for(uint16_t i = 0;i<4096/2;i++)
//		{
//			Serial_Printf(USART1,"%d\r,%d\r,%ld\r,%ld\r,%ld\r,%ld\r,%ld\r\n",(int)FFT_data[i]/4096,i,freq1,freq2,freq3,freq4,freq5);
//		}
//		for(uint16_t i = 0;i<480;i++)
//		{
//			Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)User_adc[i]*120/4096);
//			
//			Serial_Printf(USART1,"add s0.id,1,%d\xff\xff\xff",(int)90);
//		}
			//Serial_Printf(USART1,"%d\r,%d\r\n",g_freq,g_ampl);
			//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",g_ampl*100);
		
		
		
		
		
		//Serial_Printf(USART1,"%d\r\n",527);
		//LED_Shine(100);
		
//		if(Freq > 30000)
//		{
//			Freq = 1000;
//		}
//		else{
//			Freq += 1000;
//		}
		//delay_ms(1000);
		//Freq += 100;
		//Wave_Sin(DAC_out,30000,Ampl,0,Freq,50,0);
		//UserDAC1_Init(DAC_out);
	}
}

void main_thread(void)
{
	if(Serial_GetRxFlag1() == 1)//串口1接收消息
	{
		if(APP_UART_Page(Serial_RxPacket1[0]) == 0x01)
		{
			SingleFreq_thread();//thread 1
		}
		else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x02)
		{
			AmplFreq_thread();
		}
		else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x03)
		{
			Back_thread();
		}
	}
}

void SingleFreq_thread(void)
{
	Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",527);
	
	
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x03) //0x00  主界面
			{
				Back_thread();
			}
		}
		else
		{
			cfft_f32_mag(User_adc,FFT_data);
			//Find_freq_ampl_mult(FFT_data,&g_ampl,&freq1,&freq2,&freq3,&freq4,&freq5);
			//Judge_freqpoint_area(FFT_data,&filter_item);
			Find_freq_ampl(FFT_data,&g_ampl,&g_freq,&g_index);
			//Judge_freqpoint_area(FFT_data,&filter_item);
			//filter_item = JudgeWave(FFT_data);
			
			
			if(filter_item == 1)
			{
				Serial_Printf(USART1,"t4.txt=\"A滤波器\"\xff\xff\xff");
			}else if(filter_item == 2)
			{
				Serial_Printf(USART1,"t4.txt=\"B滤波器\"\xff\xff\xff");
			}else if(filter_item == 3)
			{
				Serial_Printf(USART1,"t4.txt=\"C滤波器\"\xff\xff\xff");
			}else
			{
				Serial_Printf(USART1,"t4.txt=\"未知\"\xff\xff\xff");
			}
		}
	}
}

void AmplFreq_thread(void)//62.5
{

	Serial_Printf(USART1,"cle s0.id,0\xff\xff\xff");
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x03) //0x00  主界面
			{
				Back_thread();
			}
		}
		else
		{
			if(sweep_freq >= 30000)
			{
				sweep_freq = 10;
			}
			for(uint16_t i = 0;i<480;i++)
			{
				sweep_freq += 62.5;
				AD9959_Set_Fre(CH0, sweep_freq);
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
				delay_ms(2);
				freq_ampl_ad[i] = Get_AD2_Average(ADC_Channel_8,5);
			}
			max_ampl = 0;
			low_find_ok = 0;
			for(uint16_t i = 0;i<480;i++)
			{
				if(max_ampl<freq_ampl_ad[i])
				{
					max_ampl = freq_ampl_ad[i];
					max_ampl_index = i;
				}
				t_ad[i] = freq_ampl_ad[i];
			}
			for(uint16_t i = 0;i<480;i++)
			{
				if(t_ad[i] >= (uint32_t)(max_ampl*0.707-30) && t_ad[i] <= (uint32_t)(max_ampl*0.707+30) && low_find_ok == 0)
				{
					low_freq = i*62.5;
					t_i = i;
					Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",(uint32_t)low_freq);
					low_find_ok = 1;
					break;
				}
			}
			for(uint16_t i = t_i+7;i<480;i++)
			{
				if(t_ad[i] >= (uint32_t)(max_ampl*0.707-30) && t_ad[i] <= (uint32_t)(max_ampl*0.707+30) && low_find_ok == 1)
				{
					high_freq = i*62.5;
					Serial_Printf(USART1,"x2.val=%d\xff\xff\xff",(uint32_t)high_freq);
					break;
				}
			}
			
			for(uint16_t i = 0;i<480;i++)
			{
				//向曲线s0的通道0传输1个数据,add指令不支持跨页面
				Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(uint32_t)freq_ampl_ad[i]*160/4095);
				Serial_Printf(USART1,"add s0.id,1,%d\xff\xff\xff",(uint32_t)(max_ampl*0.707*160/4095));
				
	//			Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",ref_ampl*1000);
	//			Serial_Printf(USART1,"x2.val=%d\xff\xff\xff",(uint32_t)max_ampl*1000);
			}
		}
	}
}
void Back_thread(void)
{
	while(1)
	{
		main_thread();
	}
	
}
void AD9959_All_Init(void)
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	//AD9959_Set_Fre(CH1, 9990000);//SD载波	//设置通道0频率100000Hz
	AD9959_Set_Fre(CH0, 1000);//SD调制	//设置通道1频率100000Hz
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
void Find_freq_ampl(float32_t *Input,uint16_t * r_ampl,uint16_t * r_freq,uint16_t * maxmag_index)
{
	float32_t Data[MAX_FFT_N];
	double t_ampl,t_freq;
	double freqpoint_index;
	for(uint16_t i = 0;i<4096;i++)
	{
		Data[i] = Input[i];
	}
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*maxmag_index = i;
			*r_freq = (uint16_t)(48.828125*freqpoint_index);
		}
	}
	//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(int)(t_ampl*355.871));
}

void Find_freq_ampl_mult(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq1,uint32_t * r_freq2,uint32_t * r_freq3,uint32_t * r_freq4,uint32_t * r_freq5)
{
	float32_t Data[MAX_FFT_N];
	double t_ampl,t_freq;
	double freqpoint_index;
	uint32_t meanfreq_point[5];
	
	for(uint16_t i = 0;i<4096;i++)
	{
		Data[i] = Input[i];
	}
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq1 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	for(uint16_t i = freqpoint_index - 8;i<freqpoint_index+8;i++)
	{
		Data[i] = 0;
	}
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq2 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	for(uint16_t i = freqpoint_index - 8;i<freqpoint_index+8;i++)
	{
		Data[i] = 0;
	}
	
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq3 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	for(uint16_t i = freqpoint_index - 8;i<freqpoint_index+8;i++)
	{
		Data[i] = 0;
	}
	
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq4 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	for(uint16_t i = freqpoint_index - 8;i<freqpoint_index+8;i++)
	{
		Data[i] = 0;
	}
	
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq5 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	for(uint16_t i = freqpoint_index - 8;i<freqpoint_index+8;i++)
	{
		Data[i] = 0;
	}
	//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(int)(t_ampl*355.871));
}







void Judge_freqpoint_area(float32_t * Input,uint8_t * r_filter)
{
	uint8_t a,c,b,max;
	uint16_t ampl = 0;
	uint32_t mean_freq_point[5];
	 
	Find_freq_ampl_mult(Input,&ampl,&mean_freq_point[0],&mean_freq_point[1],&mean_freq_point[2],&mean_freq_point[3],&mean_freq_point[4]);
	freqpoint_num = JudgeWave(Input);
	a=0;
	b=0;
	c=0;
	max =0;
	for(uint16_t i= 0;i<5;i++)
	{
		if(freqpoint_num > 4)//b_filter
		{
			b++;
		}
		if((mean_freq_point[i] > 13000) &&  (mean_freq_point[i] < 20000) &&  (mean_freq_point[0]>14980)  && (mean_freq_point[0] < 18900)) //c_filter
		{
			c++;
		}
		else//(mean_freq_point[i] > 1500) && (mean_freq_point[i] < 5500) ||( mean_freq_point[0]>1800  && mean_freq_point[0] < 5100)) //a_filter
		{
			a++;
		}
	}
	
	max = (a>b)?a:b;
	max = (max>c)?max:c;
	
	if(max == c)//c_filter
	{
		*r_filter = 3;
	}
	else if(max == a)//a_filter
	{
		*r_filter = 1;
	}
	else if(max == b)//b_filter
	{
		*r_filter = 2;
	}else
	{
		*r_filter = 0;
	}
	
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

void Sweep(void)
{
	for(uint16_t i = 1000;i< 30000;i++)
	{
		AD9959_Set_Fre(CH0, i);//SD调制	//设置通道1频率100000Hz
		IO_Update();
		delay_ms(1);
	}
	
}






