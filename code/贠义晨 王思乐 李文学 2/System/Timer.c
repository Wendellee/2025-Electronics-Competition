#include "stm32f10x.h"                  // Device header
#include "Timer.h"
#include "Delay.h"
 u8 data;
 u8 re_data;
int flag3 = 0;
int flag2 = 0;
int flag = 0;
void GPIO_init() {
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	PA0 = 1;
	
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_1;//PA1
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; //PA0设置成输入，默认下拉	  
	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.1
	PA1 = 1;
}
void Timer_Init(u32 psc, u32 arr)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = arr - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = psc - 1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	GPIO_init();
	TIM_Cmd(TIM2, ENABLE);
	
}

void send_data() {
		if(flag && flag < 10) {
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);	

			PA0 = (data >> (flag - 1)) & 0x01;
			flag++;
		} else if(!flag) {
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);	
			PA0 = 0;
			flag++;
		} else {
			PA0 = 1;
			flag = 0;
			TIM_Cmd(TIM2, DISABLE);
			TIM_ITConfig(TIM2,TIM_IT_Update,DISABLE);
			Delay_ms(1);
			EXTI->IMR |= EXTI_Line1;
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);	
		}
}

void recive_data() {
		int i = 0;
		int counter = 0;
		if(flag2 && flag2 < 17) {
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);	
			for(i = 0; i < 9; i++) 
				counter += GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1);
			re_data = (!(flag2 % 2) && flag2 < 16) ? ((counter > 3) ? (re_data|0x80)>>1 : re_data >> 1) : (flag2 == 16 && counter > 3) ? (re_data|0x80) : re_data;
			flag2++;
		} else if(!flag2) {
			re_data = 0;
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);	
			for(i = 0; i < 3; i++) {
				if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)) {
					TIM_Cmd(TIM2, DISABLE);
					EXTI->IMR |= EXTI_Line1;
					break;
				}
			} 
			
			if(!GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1))
				flag2++;
		} else {
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);	
			flag2 = 0;	
			flag3 = 1;
			PA1 = 1;
			TIM2->ARR = 750;						
		}
}


void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		if(!flag3)
			recive_data();
		else 
			send_data();
	}
}


void EXTIX_Init(void) {
 	  EXTI_InitTypeDef EXTI_InitStructure;
 	  NVIC_InitTypeDef NVIC_InitStructure;
  	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//外部中断，需要使能AFIO时钟
	
    //GPIOA.1	  中断线以及中断初始化配置
  	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource1);

   	EXTI_InitStructure.EXTI_Line=EXTI_Line1;
  	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;	
  	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  	EXTI_Init(&EXTI_InitStructure);		//根据EXTI_InitStruct中指定的参数初始化外设EXTI寄存器
	
		NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;			//使能按键所在的外部中断通道
  	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02;	//抢占优先级2 
  	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x02;					//子优先级1
  	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;								//使能外部中断通道
  	NVIC_Init(&NVIC_InitStructure);  	  //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器

}
void EXTI1_IRQHandler(void)
{
	TIM2->ARR = 375;
	flag3 = 0;
	flag2 = 0;
	TIM_Cmd(TIM2, ENABLE);
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	EXTI->IMR &= ~(EXTI_Line1);
	EXTI_ClearITPendingBit(EXTI_Line1);  
}