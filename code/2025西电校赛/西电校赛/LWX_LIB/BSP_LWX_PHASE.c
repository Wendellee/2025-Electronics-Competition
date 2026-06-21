#include "stm32f4xx.h"                  // Device header

//--------------------
double  CH3_Count;				//全局变量，用于计数
double  CH4_Count;				//全局变量，用于计数
//--------------------

void TIM2_Init(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);			//开启TIM2的时钟
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM2);		//选择TIM2为内部时钟，若不调用此函数，TIM默认也为内部时钟
	
	/*时基单元初始化*/
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;		//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;	//计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 0xFFFF;				//计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 0;				//预分频器，即PSC的值
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;			//重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);				//将结构体变量交给TIM_TimeBaseInit，配置TIM2的时基单元	
	
	TIM_ARRPreloadConfig(TIM2,ENABLE);
	/*TIM使能*/
	TIM_Cmd(TIM2, ENABLE);			//使能TIM2，定时器开始运行
	
}

void Phase_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	NVIC_InitTypeDef   NVIC_InitStructure;
	EXTI_InitTypeDef   EXTI_InitStructure;
	/*开启时钟*/
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);		//开启GPIOB的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);//使能SYSCFG时钟
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2|GPIO_Pin_3; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	
	/*AFIO选择中断引脚*/
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource2);//PE2 连接到中断线2
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource3);//PE3 连接到中断线3
	
	/*EXTI初始化*/
	//---------------------------------------------
	EXTI_InitStructure.EXTI_Line = EXTI_Line2 | EXTI_Line3;       // 
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising; //下降沿触发
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//中断线使能
	EXTI_Init(&EXTI_InitStructure);//配置
	 //--------------------------------
	NVIC_InitStructure.NVIC_IRQChannel = EXTI2_IRQn;//外部中断2
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x03;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x02;//子优先级2
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能外部中断通道
	NVIC_Init(&NVIC_InitStructure);//配置
	
	NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;//外部中断3
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x04;//抢占优先级2
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x04;//子优先级2
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能外部中断通道
	NVIC_Init(&NVIC_InitStructure);//配置
	 //---------------------------------
}

//外部中断2服务程序
void EXTI2_IRQHandler(void)
{
	
		CH4_Count = TIM_GetCounter(TIM2);
		EXTI_ClearITPendingBit(EXTI_Line4);		//清除外部中断14号线的中断标志位
													//中断标志位必须清除
													//否则中断将连续不断地触发，导致主程序卡死
	 EXTI_ClearITPendingBit(EXTI_Line2);//清除LINE2上的中断标志位 
}
//外部中断3服务程序
void EXTI3_IRQHandler(void)
{
	static uint8_t Flag = 1;
	if (EXTI_GetITStatus(EXTI_Line3) == SET)		//判断是否是外部中断14号线触发的中断
	{
		if(Flag == 1){TIM_SetCounter(TIM2,0);           EXTI_ClearITPendingBit(EXTI_Line3);	 Flag = 2;}
		if(Flag == 2){CH3_Count = TIM_GetCounter(TIM2); EXTI_ClearITPendingBit(EXTI_Line3);  Flag = 1;}
		
		//EXTI_ClearITPendingBit(EXTI_Line3);		//清除外部中断14号线的中断标志位
													//中断标志位必须清除											//否则中断将连续不断地触发，导致主程序卡死
	}
}

////void EXTI4_IRQHandler(void)
////{
////	if (EXTI_GetITStatus(EXTI_Line4) == SET)		//判断是否是外部中断14号线触发的中断
////	{
////		CH4_Count = TIM_GetCounter(TIM1);
////		
////		EXTI_ClearITPendingBit(EXTI_Line4);		//清除外部中断14号线的中断标志位
////													//中断标志位必须清除
////													//否则中断将连续不断地触发，导致主程序卡死
////	}
////}

