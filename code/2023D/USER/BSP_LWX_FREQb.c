/* Include ----------------------------------- */
#include "BSP_LWX_FREQb.h"
/* Define In Header --------------------------- */

/* User Variable ------------------------------ */
uint32_t TIM7_LastCnt;
uint32_t TIM_ExtCntFreq; //频率为TIM_ExtCntFreq 
/* Function ----------------------------------- */
// A code block
void TIM2_Cnt_Init(void)
{
	//初始化句柄
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	//缺省值配置
	TIM_DeInit(TIM2);
	TIM_DeInit(TIM7);
	//开启时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2|RCC_APB1Periph_TIM7,ENABLE);     
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	//初始化引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3; //GPIOA0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;      
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOB,&GPIO_InitStructure); //初始化PA0
	//引脚复用
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource3,GPIO_AF_TIM2); 
	//TIM2时基单元配置->负责计数    作为外部时钟计数
	TIM_TimeBaseStructure.TIM_Prescaler=0; 
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; 
	TIM_TimeBaseStructure.TIM_Period=0xFFFFFFFF;  
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseStructure); 
	TIM_TIxExternalClockConfig(TIM2,TIM_TIxExternalCLK1Source_TI2,TIM_ICPolarity_Rising,0);
	//TIM7时基单元配置->第二级
	TIM_TimeBaseStructure.TIM_Prescaler=84-1; 
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; 
	TIM_TimeBaseStructure.TIM_Period=1-1; 
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;
	//TIM7中断
	NVIC_InitStructure.NVIC_IRQChannel = TIM7_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;         
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;                 
	NVIC_Init(&NVIC_InitStructure);       
	TIM_ITConfig(TIM7,TIM_IT_Update,ENABLE); 
	
	TIM_Cmd(TIM7,ENABLE );
	TIM_Cmd(TIM2,ENABLE );
}
void TIM7_IRQHandler(void)
{
         char        str[32];
	  //TIM_ExtCntFreq=(TIM2->CNT-TIM7_LastCnt);
        TIM_ExtCntFreq=(TIM2->CNT-TIM7_LastCnt)*(1/0.1);
	     // printf("%3.3f\n",TIM_ExtCntFreq/1.0/2.128);
        TIM7_LastCnt=TIM2->CNT;
        TIM_ClearITPendingBit(TIM7,TIM_IT_Update);
}
