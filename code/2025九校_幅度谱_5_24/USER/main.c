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
#include <stdlib.h>

/* User Temp Include --------------------------------- */
#include "LED.h"
/* LWX BSP Driver Lib -------------------------------- */
#include "BSP_LWX_LIB.h"
#include "BSP_RELAY.h"
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
uint16_t ADC_ConversionData[10000];
uint16_t ADC_ConversionData0[10000];
float32_t FFT_OutData[4096];
float32_t FFT_OutData0[4096];
float32_t Phase[4096];
float32_t Phase0[4096];

uint16_t A_freq_1 = 0;
uint16_t A_freq_2 = 0;
uint16_t B_freq_1 = 0;
uint16_t B_freq_2 = 0;
uint16_t freq1_index = 0;
uint16_t freq2_index = 0;

uint16_t Center_freq = 0;
uint16_t bp_freq = 0;

double freq1_phase_diff = 0;
double freq2_phase_diff = 0;
double freq1_phase_sum = 0;
double freq2_phase_sum = 0;
double freq1_phase_ave = 0;
double freq2_phase_ave = 0;

float32_t abs_1 = 0;
float32_t abs_2 = 0;

uint16_t noise_freq = 0;
uint16_t need_freq = 0;

uint16_t register_val = 1000;
double Vin = 0;
uint16_t error = 0;

uint8_t Flag = 0;
uint8_t right_Flag = 0;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void Find_Waveitem(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_ampl1,uint16_t * r_ampl2,uint16_t * r_freq2,uint16_t * r_center_freq);
void Find_FreqAndIndex(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_index1,uint16_t * r_freq2,uint16_t * r_index2,uint16_t * r_center_freq);
void TIM1_PWM_Init(uint16_t Center_freq);
void TIM8_PWM_Init(uint16_t Center_freq);
void real_phase(float32_t * phase0,float32_t * phase1,double * r_real_phase);
uint16_t R_set(uint16_t sample);
void Find_SingleFreq(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_index1);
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
	BSP_ADC2_GPIO_Init();
	BSP_ADC_TIM2_Init(10000);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(10000,ADC_ConversionData);
	BSP_ADC2_Init();
	BSP_ADC2_DMA_Init(10000,ADC_ConversionData0);
	BSP_MULTI_ADC3_Init();
	
	HC595_GPIO_Config();
	calculate_Resistance(register_val);
	
	SignalRelay_Init();
	SignalRelay_OFF();
	
	
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)	//如果UART1接收到数据包
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x01)//基本要求
			{
				Flag = 1;
			}
			else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x02) //提高要求
			{
				Flag = 2;
			}
		}
		
		if(Flag == 1)
		{
			for(uint16_t i = 0;i<10000;i++)
			{
				ADC_ConversionData[i] = ADC_ConversionData[i] * 5;
			}
			
			cfft_f32_mag(ADC_ConversionData,FFT_OutData);
			
			Find_SingleFreq(FFT_OutData,&A_freq_1,&freq1_index);
			
			Serial_Printf(USART1,"freq.val=%d\xff\xff\xff",(int)A_freq_1);
			TIM1_PWM_Init(A_freq_1);
			
			if(A_freq_1 <= 1000 && A_freq_1 > 0)
			{
				register_val = 2600;
				calculate_Resistance(register_val);
			}
			else if(A_freq_1 <= 1500 && A_freq_1 > 1000)
			{
				register_val = 1000;
				calculate_Resistance(register_val);
			}
			else if(A_freq_1 <= 2000 && A_freq_1 > 1500)
			{
				register_val = 2200;
				calculate_Resistance(register_val);
			}
			else if(A_freq_1 <= 2600 && A_freq_1 > 2000)
			{
				register_val = 4000;
				calculate_Resistance(register_val);
			}
			else if(A_freq_1 <= 2900 && A_freq_1 > 2600)
			{
				register_val = 1500;
				calculate_Resistance(register_val);
			}
			else if(A_freq_1 <= 3500 && A_freq_1 > 2900)
			{
				register_val = 800;
				calculate_Resistance(register_val);
			}
//			else
//			{
//				register_val = 1000;
//				calculate_Resistance(register_val);
//			}
//			Vin = (int)((double)Get_AD3_Average(11,50) * 3300 / 4095);
//			register_val = R_set(Vin);
			
			
			Serial_Printf(USART1,"cle s0.id,0\xff\xff\xff");
			Serial_Printf(USART1,"cle s0.id,1\xff\xff\xff");
			
			for(uint16_t i = 0;i<307;i++)
			{
				//Serial_Printf(USART1,"%d\r,%d\r,%d\r,%d\r,%d\r\n",Target_freq_1,Target_freq_2,Center_freq,i,(int)(FFT_OutData[i]/4096));
				//Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(ADC_ConversionData[i]));
				Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(FFT_OutData[i*6]/4096));
			}
		}
		
		if(Flag == 2)
		{
			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x01)//开始识别
			{
				Serial_Printf(USART1,"t8.txt=\"干扰源频率\"\xff\xff\xff");
				Serial_Printf(USART1,"t12.txt=\"声源频率\"\xff\xff\xff");
				for(uint16_t i = 0;i<10000;i++)
					{
						ADC_ConversionData[i] = ADC_ConversionData[i] * 10;
					}
				
				for(uint16_t i = 0;i<3;i++) //average
				{
					cfft_f32_mag(ADC_ConversionData,FFT_OutData);
					cfft_f32_mag(ADC_ConversionData0,FFT_OutData0);
					
					cfft_f32_phase(ADC_ConversionData,Phase);
					cfft_f32_phase(ADC_ConversionData0,Phase0);
					//Find_Waveitem(FFT_OutData,&Target_freq_1,&Target_ampl_1,&Target_ampl_2,&Target_freq_2,&Center_freq);
					Find_FreqAndIndex(FFT_OutData,&A_freq_1,&freq1_index,&A_freq_2,&freq2_index,&Center_freq);
					Find_FreqAndIndex(FFT_OutData0,&B_freq_1,&freq1_index,&B_freq_2,&freq2_index,&Center_freq);
					
					real_phase(&(Phase0[freq1_index]),&(Phase[freq1_index]),&freq1_phase_diff);
					real_phase(&(Phase0[freq2_index]),&(Phase[freq2_index]),&freq2_phase_diff);
					
					freq1_phase_sum = freq1_phase_sum + freq1_phase_diff;
					freq2_phase_sum = freq2_phase_sum + freq2_phase_diff;
				}
				
				freq1_phase_ave = freq1_phase_sum / 3;
				freq2_phase_ave = freq2_phase_sum / 3;
				
				
					if(freq1_phase_ave < 180)
					{
						abs_1 = freq1_phase_ave;
					}
					else
					{
						abs_1 = 360-freq1_phase_ave;
					}
					
					if(freq2_phase_ave < 180)
					{
						abs_2 = freq2_phase_ave;
					}
					else
					{
						abs_2 = 360-freq2_phase_ave;
					}
					//
					if(abs_1 < abs_2)
					{
						noise_freq = A_freq_1;
						need_freq = A_freq_2;
					}
					else if(abs_1 > abs_2)
					{
						noise_freq = A_freq_2;
						need_freq = A_freq_1;
					}
				
				//----------------------------------
				if((noise_freq > 800 && noise_freq < 3000) || (need_freq > 300 && need_freq < 3400))
				{
					Serial_Printf(USART1,"noise.val=%d\xff\xff\xff",(int)noise_freq);
					Serial_Printf(USART1,"need.val=%d\xff\xff\xff",(int)need_freq);
					right_Flag = 1;
				}
				else
				{
					Serial_Printf(USART1,"noise.val=%d\xff\xff\xff",(int)need_freq);
					Serial_Printf(USART1,"need.val=%d\xff\xff\xff",(int)noise_freq);
					right_Flag = 0;
				}
				
				//Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",(int)need_freq*100);
			
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x02) //开始抑制
			{
				SignalRelay_ON();
				if(right_Flag == 0)
				{
					TIM1_PWM_Init(noise_freq);
					Vin = (double)Get_AD3_Average(11,5) * 3300 / 4095;
					R_set(Vin);
				}
				if(right_Flag == 1)
				{
					TIM1_PWM_Init(need_freq);
					Vin = (double)Get_AD3_Average(11,5) * 3300 / 4095;
					R_set(Vin);
				}
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x03) //停止抑制
			{
				SignalRelay_OFF();
				//TIM1_PWM_Init(need_freq);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x04) //切换
			{
				Serial_Printf(USART1,"t8.txt=\"声源频率\"\xff\xff\xff");
				Serial_Printf(USART1,"t12.txt=\"干扰源频率\"\xff\xff\xff");
				SignalRelay_ON();
				if(right_Flag == 0)
				{
					TIM1_PWM_Init(need_freq);
					Vin = (double)Get_AD3_Average(11,5) * 3300 / 4095;
					R_set(Vin);
				}
				if(right_Flag == 1)
				{
					TIM1_PWM_Init(noise_freq);
					Vin = (double)Get_AD3_Average(11,5) * 3300 / 4095;
					R_set(Vin);
				}
			}
			else
			{
				for(uint16_t i = 0;i<10000;i++)
				{
					ADC_ConversionData[i] = ADC_ConversionData[i] * 10;
				}
				
				cfft_f32_mag(ADC_ConversionData,FFT_OutData);
				cfft_f32_mag(ADC_ConversionData0,FFT_OutData0);
				
				cfft_f32_phase(ADC_ConversionData,Phase);
				cfft_f32_phase(ADC_ConversionData0,Phase0);
				//Find_Waveitem(FFT_OutData,&Target_freq_1,&Target_ampl_1,&Target_ampl_2,&Target_freq_2,&Center_freq);
				Find_FreqAndIndex(FFT_OutData,&A_freq_1,&freq1_index,&A_freq_2,&freq2_index,&Center_freq);
				Find_FreqAndIndex(FFT_OutData0,&B_freq_1,&freq1_index,&B_freq_2,&freq2_index,&Center_freq);
				
				real_phase(&(Phase0[freq1_index]),&(Phase[freq1_index]),&freq1_phase_diff);
				real_phase(&(Phase0[freq2_index]),&(Phase[freq2_index]),&freq2_phase_diff);
				
				if(freq1_phase_diff < 180)
				{
					abs_1 = freq1_phase_diff;
				}
				else
				{
					abs_1 = 360-freq1_phase_diff;
				}
				
				if(freq2_phase_diff < 180)
				{
					abs_2 = freq2_phase_diff;
				}
				else
				{
					abs_2 = 360-freq2_phase_diff;
				}
				
				Serial_Printf(USART1,"u1_freq.val=%d\xff\xff\xff",(int)A_freq_1);
				Serial_Printf(USART1,"u2_freq.val=%d\xff\xff\xff",(int)A_freq_2);
				Serial_Printf(USART1,"u1_phase.val=%d\xff\xff\xff",(int)abs_1);
				Serial_Printf(USART1,"u2_phase.val=%d\xff\xff\xff",(int)abs_2);
				
				Serial_Printf(USART1,"cle s0.id,0\xff\xff\xff");
				Serial_Printf(USART1,"cle s0.id,1\xff\xff\xff");
				
				for(uint16_t i = 0;i<307;i++)
				{
					//Serial_Printf(USART1,"%d\r,%d\r,%d\r,%d\r,%d\r\n",Target_freq_1,Target_freq_2,Center_freq,i,(int)(FFT_OutData[i]/4096));
					//Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(ADC_ConversionData[i]/28));
					Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(FFT_OutData[i*6]/4096));
				}
				}
			}
		}
	
}



uint16_t R_set(uint16_t sample)
{
	uint16_t r_R = 1000;
	sample = sample / 500;
	sample = sample * 500;
	
	if(sample > 0 && sample <= 100)
	{
		r_R = 65;
	}
	else if(sample > 100 && sample <= 200)
	{
		r_R = 195;
	}
	else if(sample > 200 && sample <= 300)
	{
		r_R = 325;
	}
	else if(sample > 300 && sample <= 400)
	{
		r_R = 455;
	}
	else if(sample > 400 && sample <= 500)
	{
		r_R = 585;
	}
	else if(sample > 500 && sample <= 600)
	{
		r_R = 715;
	}
	else if(sample > 600 && sample <= 700)
	{
		r_R = 845;
	}
	else if(sample > 700 && sample <= 800)
	{
		r_R = 975;
	}
	else if(sample > 800 && sample <= 900)
	{
		r_R = 1105;
	}
	else if(sample > 1000 && sample <= 1100)
	{
		r_R = 1365;
	}
	else if(sample > 1100 && sample <= 1200)
	{
		r_R = 1495;
	}
	else if(sample > 1200 && sample <= 1300)
	{
		r_R = 1625;
	}
	else if(sample > 1300 && sample <= 1400)
	{
		r_R = 1755;
	}
	else if(sample > 1400 && sample <= 1500)
	{
		r_R = 1885;
	}
	else if(sample > 1500 && sample <= 1600)
	{
		r_R = 2015;
	}
	else if(sample > 1600 && sample <= 1700)
	{
		r_R = 2145;
	}
	else if(sample > 1700 && sample <= 1800)  //---------------------------------
	{
		r_R = 2275;
	}
	else if(sample > 1800 && sample <= 1900)
	{
		r_R = 2405;
	}
	else if(sample > 1900 && sample <= 2000)
	{
		r_R = 2535;
	}
	else if(sample > 2000 && sample <= 2100)
	{
		r_R = 2665;
	}
	else if(sample > 2100 && sample <= 2200)
	{
		r_R = 2795;
	}
	else if(sample > 2200 && sample <= 2300)
	{
		r_R = 2925;
	}
	else if(sample > 2300 && sample <= 2400)
	{
		r_R = 3055;
	}
	else if(sample > 2400 && sample <= 2500)
	{
		r_R = 3185;
	}
	else if(sample > 2500 && sample <= 2600)
	{
		r_R = 3315;
	}
	else if(sample > 2600 && sample <= 2700)
	{
		r_R = 3445;
	}
	else if(sample > 2700 && sample <= 2800)
	{
		r_R = 3575;
	}
	else if(sample > 2800 && sample <= 2900)
	{
		r_R = 3705;
	}
	else if(sample > 2900 && sample <= 3000)
	{
		r_R = 3835;
	}
	else if(sample > 3000 && sample <= 3100)
	{
		r_R = 3965;
	}
	else if(sample > 3100 && sample <= 3200)
	{
		r_R = 4095;
	}
	return  r_R;
}

void real_phase(float32_t * phase0,float32_t * phase1,double * r_real_phase)
{
	float32_t t_real_phase = 0.0f;
	float32_t t_phase0 = *phase0;
	float32_t t_phase1 = *phase1;
	
	if(t_phase0 > 0  &&  t_phase1 > 0)
	{
		if(t_phase0 > t_phase1)
		{
			t_real_phase = t_phase0 - t_phase1;
		}
		else
		{
			t_real_phase = t_phase1 - t_phase0;
		}
	}
	else if(t_phase0 < 0  &&  t_phase1 < 0)
	{
		if(t_phase0 < t_phase1)//-3 < -2
		{
			t_real_phase = t_phase1 - t_phase0;
		}
		else
		{
			t_real_phase = t_phase0 - t_phase1;
		}
	}
	else if(t_phase0 < 0  &&  t_phase1 > 0)
	{
		t_real_phase = t_phase1 - t_phase0;
	}
	else if(t_phase0 > 0  &&  t_phase1 < 0)
	{
		t_real_phase = t_phase0 - t_phase1;
	}
	
	*r_real_phase =  (double)t_real_phase;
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
		if(Input[i] > t_ampl1 && Input[i] > 50)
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
		if(Input[i] > t_ampl2 && Input[i] > 50)
		{
			t_ampl2 = Input[i];
			t_freq2 = i;
		}
	}
	
	
	*r_freq1 = (uint16_t)(t_freq1*2.44140625);
	*r_freq2 = (uint16_t)(t_freq2*2.44140625);
	*r_ampl1 = (uint16_t)(t_ampl1*3.350083752);
	*r_ampl2 = (uint16_t)(t_ampl2*3.350083752);
	if((t_freq2*2.44140625) > (t_freq1*2.44140625))
	{
		*r_center_freq = (t_freq2*2.44140625);
	}
	else
	{
		*r_center_freq = (t_freq1*2.44140625);
	}
	//*r_center_freq = (uint16_t)(t_freq2+t_freq1)*6.103515625;
}


void Find_FreqAndIndex(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_index1,uint16_t * r_freq2,uint16_t * r_index2,uint16_t * r_center_freq)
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
	
	
	//*r_freq1 = (uint16_t)(t_freq1*2.44140625);
	//*r_freq2 = (uint16_t)(t_freq2*2.44140625);
	*r_index1 = (uint16_t)(t_freq1);
	*r_index2 = (uint16_t)(t_freq2);
	if((t_freq2*2.44140625) > (t_freq1*2.44140625))
	{
		//*r_center_freq = (t_freq2*2.44140625);
		*r_freq1 = (uint16_t)(t_freq1*2.44140625);
		*r_freq2 = (uint16_t)(t_freq2*2.44140625);
	}
	else
	{
		*r_freq2 = (uint16_t)(t_freq1*2.44140625);
		*r_freq1 = (uint16_t)(t_freq2*2.44140625);
		//*r_center_freq = (t_freq1*2.44140625);
	}
	//*r_center_freq = (uint16_t)(t_freq2+t_freq1)*6.103515625;
}

void Find_SingleFreq(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_index1)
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
	*r_index1 = (uint16_t)(t_freq1);
	*r_freq1 = (uint16_t)(t_freq1*2.44140625);
}

void TIM1_PWM_Init(uint16_t Center_freq)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);  	//TIM1时钟使能    
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); 	//使能PORTA时钟	
	//复用不能写成下面,会出问题
	//GPIO_PinAFConfig(GPIOA,GPIO_PinSource8|GPIO_PinSource11,GPIO_AF_TIM1); //GPIO复用为定时器1
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource8, GPIO_AF_TIM1); //复用GPIOA_Pin8为TIM1_Ch1, 
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource11, GPIO_AF_TIM1);//复用GPIOA_Pin11为TIM1_Ch4,注意没有CH4N 
	//分开写
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_11;           //GPIO
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        //复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;      //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;        //上拉
	GPIO_Init(GPIOA,&GPIO_InitStructure);              //初始化P
	
	TIM_TimeBaseStructure.TIM_Prescaler=0x0;  //定时器分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period= (1680000 / Center_freq) - 1;   //自动重装载值
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	//TIM_TimeBaseStructure.TIM_RepetitionCounter = 0x0;//默认就为0
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseStructure);//初始化定时器1
	//初始化TIM1  PWM模式	
	//PWM 模式 1–– 在递增计数模式下，只要 TIMx_CNT<TIMx_CCR1，通道 1 便为有效状态，否则为无效状态。在递减计数模式下，
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //PWM1为正常占空比模式，PWM2为反极性模式
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low; //输出极性:TIM输出比较极性低,有效电平为低电平
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
	//在空闲时输出     低,这里的设置可以改变TIM_OCPolarity 如果没这句，第1通道有问题

	TIM_OCInitStructure.TIM_Pulse = (840000 / Center_freq); //输入通道1 CCR1（占空比数值）
	TIM_OC1Init(TIM1, &TIM_OCInitStructure); //Ch1初始化 

	TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);  //使能TIM1在CCR1上的预装载寄存器,CCR自动装载默认也是打开的
	TIM_ARRPreloadConfig(TIM1,ENABLE);//ARPE使能 
	TIM_Cmd(TIM1, ENABLE);  //使能TIM1
	TIM_CtrlPWMOutputs(TIM1, ENABLE);//使能TIM1的PWM输出，TIM1与TIM8有效,如果没有这行会问题
}

void TIM8_PWM_Init(uint16_t Center_freq)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8,ENABLE);  	//TIM1时钟使能    
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); 	//使能PORTA时钟	
	//复用不能写成下面,会出问题
	//GPIO_PinAFConfig(GPIOA,GPIO_PinSource8|GPIO_PinSource11,GPIO_AF_TIM1); //GPIO复用为定时器1
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_TIM8); //复用GPIOA_Pin8为TIM1_Ch1, 
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_TIM8);//复用GPIOA_Pin11为TIM1_Ch4,注意没有CH4N 
	//分开写
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;           //GPIO
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        //复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;      //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;        //上拉
	GPIO_Init(GPIOC,&GPIO_InitStructure);              //初始化P
	
	TIM_TimeBaseStructure.TIM_Prescaler=0x0;  //定时器分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period= (1680000 / Center_freq) - 1;   //自动重装载值
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	//TIM_TimeBaseStructure.TIM_RepetitionCounter = 0x0;//默认就为0
	TIM_TimeBaseInit(TIM8,&TIM_TimeBaseStructure);//初始化定时器1
	//初始化TIM1  PWM模式	
	//PWM 模式 1–– 在递增计数模式下，只要 TIMx_CNT<TIMx_CCR1，通道 1 便为有效状态，否则为无效状态。在递减计数模式下，
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //PWM1为正常占空比模式，PWM2为反极性模式
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low; //输出极性:TIM输出比较极性低,有效电平为低电平
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
	//在空闲时输出     低,这里的设置可以改变TIM_OCPolarity 如果没这句，第1通道有问题

	TIM_OCInitStructure.TIM_Pulse = (840000 / Center_freq); //输入通道1 CCR1（占空比数值）
	TIM_OC1Init(TIM8, &TIM_OCInitStructure); //Ch1初始化 

	TIM_OC1PreloadConfig(TIM8, TIM_OCPreload_Enable);  //使能TIM1在CCR1上的预装载寄存器,CCR自动装载默认也是打开的
	TIM_ARRPreloadConfig(TIM8,ENABLE);//ARPE使能 
	TIM_Cmd(TIM8, ENABLE);  //使能TIM1
	TIM_CtrlPWMOutputs(TIM8, ENABLE);//使能TIM1的PWM输出，TIM1与TIM8有效,如果没有这行会问题
}

