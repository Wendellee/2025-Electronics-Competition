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
uint16_t ADC_ConversionData[10000];
float32_t FFT_OutData[4096];
uint16_t ADC_ConversionData0[10000];
float32_t FFT_OutData0[4096];
uint16_t Target_freq_1 = 0;
uint16_t Target_freq_2 = 0;
uint16_t Target_ampl_1 = 0;
uint16_t Target_ampl_2 = 0;
uint16_t Center_freq = 0;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void Find_Waveitem(float32_t * FFT_data,uint16_t * r_freq1,uint16_t * r_ampl1,uint16_t * r_ampl2,uint16_t * r_freq2,uint16_t * r_center_freq);

void TIM1_PWM_Init(uint16_t Center_freq);
void TIM8_PWM_Init(uint16_t Center_freq);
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
	//BSP_ADC2_GPIO_Init();
	BSP_ADC_TIM2_Init(10000);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(10000,ADC_ConversionData);
	//BSP_ADC2_Init();
	//BSP_ADC2_DMA_Init(10000,ADC_ConversionData0);
	//TIM1_PWM_Init();
	
	while(1)
	{
		
		cfft_f32_mag(ADC_ConversionData,FFT_OutData);
		//cfft_f32_mag(ADC_ConversionData0,FFT_OutData0);
		Find_Waveitem(FFT_OutData,&Target_freq_1,&Target_ampl_1,&Target_ampl_2,&Target_freq_2,&Center_freq);
		Serial_Printf(USART1,"u1_freq.val=%d\xff\xff\xff",Target_freq_1);
//		Serial_Printf(USART1,"u1_vpp.val=%d\xff\xff\xff",Target_ampl_1);
		Serial_Printf(USART1,"u2_freq.val=%d\xff\xff\xff",Target_freq_2);
//		Serial_Printf(USART1,"u2_Vpp.val=%d\xff\xff\xff",Target_ampl_2);
//		
		Serial_Printf(USART1,"cle s0.id,0\xff\xff\xff");
		Serial_Printf(USART1,"cle s0.id,1\xff\xff\xff");
//		Serial_Printf(USART1,"cle s0.id,2\xff\xff\xff");
//		Serial_Printf(USART1,"cle s0.id,3\xff\xff\xff");
		for(uint16_t i = 0;i<460;i++)
		{
			//Serial_Printf(USART1,"%d\r,%d\r,%d\r,%d\r,%d\r\n",Target_freq_1,Target_freq_2,Center_freq,i,(int)(FFT_OutData[i]/4096));
			Serial_Printf(USART1,"add s0.id,0,%d\xff\xff\xff",(int)(ADC_ConversionData[i]/30));
			Serial_Printf(USART1,"add s0.id,1,%d\xff\xff\xff",(int)(FFT_OutData[i*4]/4096));
//			Serial_Printf(USART1,"add s0.id,2,%d\xff\xff\xff",(int)(ADC_ConversionData0[i]/20));
			//Serial_Printf(USART1,"add s0.id,3,%d\xff\xff\xff",(int)(FFT_OutData0[i*4]/4096));
		}
		delay_ms(500);
//		for(uint16_t i = 0;i<MAX_FFT_N / 2 -1;i++)
//		{
//			Serial_Printf(USART1,"%d\r,%d\r,%d\r,%d\r,%d\r,%d\r\n",i,(uint32_t)FFT_OutData[i]/2048,Target_freq_1,Target_ampl_1,Target_freq_2,Center_freq);
//		}
		
		TIM1_PWM_Init(Center_freq);
		TIM8_PWM_Init(Center_freq);
		
		//Serial_Printf(USART1,"%d\r\n",527);
		//LED_Shine(100);
		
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

