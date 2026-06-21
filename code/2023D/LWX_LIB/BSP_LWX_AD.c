/*
*********************************************************************************************************
*
*	模块名称 : BSP_LWX_AD
*	文件名称 : BSP_LWX_AD.c
*	版    本 : V1.0
*	说    明 : 控制三路ADC采集  可设置采样率 传入数组大小  数组指针
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ---------------------------- */
#include "BSP_LWX_AD.h"
//-----BSP_Driver_Control_Unit----------------------
void BSP_ADC1_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
		
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource1,GPIO_AF_TIM2);                     //打开引脚复用功能//
	GPIO_InitStructure.GPIO_Mode					=GPIO_Mode_AN;                //模拟输入//
	GPIO_InitStructure.GPIO_Pin					=GPIO_Pin_1;                  //PA0//
	GPIO_InitStructure.GPIO_PuPd					=GPIO_PuPd_NOPULL;            //不上拉//
	GPIO_InitStructure.GPIO_Speed					=GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStructure);
}
void BSP_ADC2_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
		
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource0,GPIO_AF_TIM3);                     //打开引脚复用功能//
	GPIO_InitStructure.GPIO_Mode					=GPIO_Mode_AN;                //模拟输入//
	GPIO_InitStructure.GPIO_Pin					=GPIO_Pin_0;                  //PA0//
	GPIO_InitStructure.GPIO_PuPd					=GPIO_PuPd_NOPULL;            //不上拉//
	GPIO_InitStructure.GPIO_Speed					=GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}
void BSP_ADC3_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
		
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	
	GPIO_PinAFConfig(GPIOC,GPIO_PinSource1,GPIO_AF_TIM3);                     //打开引脚复用功能//
	GPIO_InitStructure.GPIO_Mode					=GPIO_Mode_AN;                //模拟输入//
	GPIO_InitStructure.GPIO_Pin						=GPIO_Pin_1;                  //PA0//
	GPIO_InitStructure.GPIO_PuPd					=GPIO_PuPd_NOPULL;            //不上拉//
	GPIO_InitStructure.GPIO_Speed					=GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOC,&GPIO_InitStructure);
}


void BSP_ADC_TIM2_Init(uint32_t SampleRate)
{ 
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision		=TIM_CKD_DIV1;                     //不分频//
	TIM_TimeBaseInitStructure.TIM_CounterMode		=TIM_CounterMode_Up;               //向上计数//
	TIM_TimeBaseInitStructure.TIM_Period			=84-1;                             //ARR//
	TIM_TimeBaseInitStructure.TIM_Prescaler			=(1000000/SampleRate)-1;                              //PSC//
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;                       
	
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	TIM_SelectOutputTrigger(TIM2,TIM_TRGOSource_Update);
	TIM_Cmd(TIM2,ENABLE);
	
}

void BSP_ADC_TIM3_Init(uint32_t SampleRate)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision		=TIM_CKD_DIV1;                     //不分频//
	TIM_TimeBaseInitStructure.TIM_CounterMode		=TIM_CounterMode_Up;               //向上计数//
	TIM_TimeBaseInitStructure.TIM_Period			=84-1;                             //ARR//
	TIM_TimeBaseInitStructure.TIM_Prescaler			=(1000000/SampleRate)-1;                              //PSC//
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;                       
	
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);
	TIM_SelectOutputTrigger(TIM3,TIM_TRGOSource_Update);
	TIM_Cmd(TIM3,ENABLE);
	
}

void BSP_ADC1_Init(void)
{	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	//*******ADC普通配置*********//
	ADC_CommonInitStructure.ADC_DMAAccessMode		=ADC_DMAAccessMode_Disabled;                  //ADC_DMA失能，多重ADC模式下势能//     
	ADC_CommonInitStructure.ADC_Mode			=ADC_Mode_Independent;                        //ADC独立模式//
	ADC_CommonInitStructure.ADC_Prescaler			=ADC_Prescaler_Div2;                          //2分频//
	ADC_CommonInitStructure.ADC_TwoSamplingDelay		=ADC_TwoSamplingDelay_10Cycles;               //两次转换之间的时间差//   10
	
	ADC_CommonInit(&ADC_CommonInitStructure);
	
	//*******ADC配置**********//
	ADC_InitStructure.ADC_ContinuousConvMode			=DISABLE;                                      //单次转换//
	ADC_InitStructure.ADC_DataAlign					=ADC_DataAlign_Right;                          //数据右对齐//
	ADC_InitStructure.ADC_ExternalTrigConv				=ADC_ExternalTrigConv_T2_TRGO;                 //TIM2的更新(溢出)事件//
	ADC_InitStructure.ADC_ExternalTrigConvEdge			=ADC_ExternalTrigConvEdge_Rising;              //极性：上升沿//
	ADC_InitStructure.ADC_NbrOfConversion				=1;                                            //通道数：1//
	ADC_InitStructure.ADC_Resolution				=ADC_Resolution_12b;                           //数据12位//
	ADC_InitStructure.ADC_ScanConvMode				=DISABLE;                                      //不扫描//
	        
	ADC_Init(ADC1,&ADC_InitStructure);
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_15Cycles); 	      //规则组通道配置//    
	ADC_DMARequestAfterLastTransferCmd(ADC1,ENABLE);
	ADC_DMACmd(ADC1,ENABLE); 
	ADC_Cmd(ADC1,ENABLE);
}
void BSP_ADC2_Init(void)
{	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2,ENABLE);
	//*******ADC普通配置*********//
	ADC_CommonInitStructure.ADC_DMAAccessMode		=ADC_DMAAccessMode_Disabled;                  //ADC_DMA失能，多重ADC模式下势能//     
	ADC_CommonInitStructure.ADC_Mode				=ADC_Mode_Independent;                        //ADC独立模式//
	ADC_CommonInitStructure.ADC_Prescaler			=ADC_Prescaler_Div2;                          //2分频//
	ADC_CommonInitStructure.ADC_TwoSamplingDelay	=ADC_TwoSamplingDelay_10Cycles;               //两次转换之间的时间差//   10
	
	ADC_CommonInit(&ADC_CommonInitStructure);
	
	//*******ADC配置**********//
	ADC_InitStructure.ADC_ContinuousConvMode			=DISABLE;                                      //单次转换//
	ADC_InitStructure.ADC_DataAlign					=ADC_DataAlign_Right;                          //数据右对齐//
	ADC_InitStructure.ADC_ExternalTrigConv				=ADC_ExternalTrigConv_T2_TRGO;                 //TIM2的更新(溢出)事件//
	ADC_InitStructure.ADC_ExternalTrigConvEdge			=ADC_ExternalTrigConvEdge_Rising;              //极性：上升沿//
	ADC_InitStructure.ADC_NbrOfConversion				=1;                                            //通道数：1//
	ADC_InitStructure.ADC_Resolution				=ADC_Resolution_12b;                           //数据12位//
	ADC_InitStructure.ADC_ScanConvMode				=DISABLE;                                      //不扫描//
	        
	ADC_Init(ADC2,&ADC_InitStructure);
	ADC_RegularChannelConfig(ADC2,ADC_Channel_8,1,ADC_SampleTime_15Cycles); 	      //规则组通道配置//    
	ADC_DMARequestAfterLastTransferCmd(ADC2,ENABLE);
	ADC_DMACmd(ADC2,ENABLE); 
	ADC_Cmd(ADC2,ENABLE);
}
void BSP_ADC3_Init(void)
{	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3,ENABLE);
	//*******ADC普通配置*********//	
	ADC_CommonInitStructure.ADC_DMAAccessMode			=ADC_DMAAccessMode_Disabled;                  //ADC_DMA失能，多重ADC模式下势能//     
	ADC_CommonInitStructure.ADC_Mode				=ADC_Mode_Independent;                        //ADC独立模式//
	ADC_CommonInitStructure.ADC_Prescaler				=ADC_Prescaler_Div2;                          //2分频//
	ADC_CommonInitStructure.ADC_TwoSamplingDelay			=ADC_TwoSamplingDelay_10Cycles;               //两次转换之间的时间差//   10
	
	ADC_CommonInit(&ADC_CommonInitStructure);
	
	//*******ADC配置**********//
	ADC_InitStructure.ADC_ContinuousConvMode			=DISABLE;                                      //单次转换//
	ADC_InitStructure.ADC_DataAlign					=ADC_DataAlign_Right;                          //数据右对齐//
	ADC_InitStructure.ADC_ExternalTrigConv				=ADC_ExternalTrigConv_T2_TRGO;                 //TIM2的更新(溢出)事件//
	ADC_InitStructure.ADC_ExternalTrigConvEdge			=ADC_ExternalTrigConvEdge_Rising;              //极性：上升沿//
	ADC_InitStructure.ADC_NbrOfConversion				=1;                                            //通道数：1//
	ADC_InitStructure.ADC_Resolution				=ADC_Resolution_12b;                           //数据12位//
	ADC_InitStructure.ADC_ScanConvMode				=DISABLE;                                      //不扫描//
	        
	ADC_Init(ADC3,&ADC_InitStructure);
	ADC_RegularChannelConfig(ADC3,ADC_Channel_11,1,ADC_SampleTime_15Cycles); 	      //规则组通道配置//    
	ADC_DMARequestAfterLastTransferCmd(ADC3,ENABLE);
	ADC_DMACmd(ADC3,ENABLE); 
	ADC_Cmd(ADC3,ENABLE);
}

void BSP_ADC1_DMA_Init(uint16_t BUFFER_SIZE,uint16_t *Input)
{
	DMA_InitTypeDef DMA_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);
	
	//DMA_DeInit(DMA2_Stream0);//or DMA2_Stream4
	DMA_InitStructure.DMA_BufferSize				=BUFFER_SIZE;                                //数组长度//
	DMA_InitStructure.DMA_Channel					=DMA_Channel_0;                              //通道0//
	DMA_InitStructure.DMA_DIR						=DMA_DIR_PeripheralToMemory;                 //传输方向：外设到内存//
	DMA_InitStructure.DMA_FIFOMode					=DMA_FIFOMode_Disable;                       //FIFO失能//
	DMA_InitStructure.DMA_FIFOThreshold				=DMA_FIFOThreshold_HalfFull;                 //FIFO传输的长度//        
	DMA_InitStructure.DMA_Memory0BaseAddr			=(uint32_t)Input;                        //内存地址//
 	DMA_InitStructure.DMA_MemoryBurst				=DMA_MemoryBurst_Single;                     //  
	DMA_InitStructure.DMA_MemoryDataSize			=DMA_MemoryDataSize_HalfWord;                //传输长度：半字//
	DMA_InitStructure.DMA_MemoryInc					=DMA_MemoryInc_Enable;                       //内存地址自增//
	DMA_InitStructure.DMA_Mode						=DMA_Mode_Circular;                            //单次搬运//
	DMA_InitStructure.DMA_PeripheralBaseAddr		=((uint32_t)&(ADC1->DR));                    //外设地址//
	DMA_InitStructure.DMA_PeripheralBurst			=DMA_PeripheralBurst_Single;                 //
	DMA_InitStructure.DMA_PeripheralDataSize		=DMA_PeripheralDataSize_HalfWord;            //半字//
	DMA_InitStructure.DMA_PeripheralInc				=DMA_PeripheralInc_Disable;                  //外设地址自增失能//
	DMA_InitStructure.DMA_Priority					=DMA_Priority_High;                          //优先级高//
	
	DMA_Init(DMA2_Stream0,&DMA_InitStructure);
	DMA_Cmd(DMA2_Stream0,ENABLE);
	
}
void BSP_ADC2_DMA_Init(uint16_t BUFFER_SIZE,uint16_t *Input)
{
	DMA_InitTypeDef DMA_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);
	
	//DMA_DeInit(DMA2_Stream3);//or DMA2_Stream2
	DMA_InitStructure.DMA_BufferSize				=BUFFER_SIZE;                                //数组长度//
	DMA_InitStructure.DMA_Channel					=DMA_Channel_1;                              //通道0//
	DMA_InitStructure.DMA_DIR					=DMA_DIR_PeripheralToMemory;                 //传输方向：外设到内存//
	DMA_InitStructure.DMA_FIFOMode					=DMA_FIFOMode_Disable;                       //FIFO失能//
	DMA_InitStructure.DMA_FIFOThreshold				=DMA_FIFOThreshold_HalfFull;                 //FIFO传输的长度//        
	DMA_InitStructure.DMA_Memory0BaseAddr				=(uint32_t)Input;                        //内存地址//
 	DMA_InitStructure.DMA_MemoryBurst				=DMA_MemoryBurst_Single;                     //  
	DMA_InitStructure.DMA_MemoryDataSize				=DMA_MemoryDataSize_HalfWord;                //传输长度：半字//
	DMA_InitStructure.DMA_MemoryInc					=DMA_MemoryInc_Enable;                       //内存地址自增//
	DMA_InitStructure.DMA_Mode					=DMA_Mode_Circular;                            //单次搬运//
	DMA_InitStructure.DMA_PeripheralBaseAddr			=((uint32_t)&(ADC2->DR));                    //外设地址//
	DMA_InitStructure.DMA_PeripheralBurst				=DMA_PeripheralBurst_Single;                 //
	DMA_InitStructure.DMA_PeripheralDataSize			=DMA_PeripheralDataSize_HalfWord;            //半字//
	DMA_InitStructure.DMA_PeripheralInc				=DMA_PeripheralInc_Disable;                  //外设地址自增失能//
	DMA_InitStructure.DMA_Priority					=DMA_Priority_High;                          //优先级高//
	
	DMA_Init(DMA2_Stream2,&DMA_InitStructure);
	DMA_Cmd(DMA2_Stream2,ENABLE);
	
}
void BSP_ADC3_DMA_Init(uint16_t BUFFER_SIZE,uint16_t *Input)
{
	DMA_InitTypeDef DMA_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);
	
	//DMA_DeInit(DMA2_Stream1);//or DMA2_Stream0
	DMA_InitStructure.DMA_BufferSize				=BUFFER_SIZE;                                //数组长度//
	DMA_InitStructure.DMA_Channel					=DMA_Channel_2;                              //通道0//
	DMA_InitStructure.DMA_DIR					=DMA_DIR_PeripheralToMemory;                 //传输方向：外设到内存//
	DMA_InitStructure.DMA_FIFOMode					=DMA_FIFOMode_Disable;                       //FIFO失能//
	DMA_InitStructure.DMA_FIFOThreshold				=DMA_FIFOThreshold_HalfFull;                 //FIFO传输的长度//        
	DMA_InitStructure.DMA_Memory0BaseAddr				=(uint32_t)Input;                        //内存地址//
 	DMA_InitStructure.DMA_MemoryBurst				=DMA_MemoryBurst_Single;                     //  
	DMA_InitStructure.DMA_MemoryDataSize				=DMA_MemoryDataSize_HalfWord;                //传输长度：半字//
	DMA_InitStructure.DMA_MemoryInc					=DMA_MemoryInc_Enable;                       //内存地址自增//
	DMA_InitStructure.DMA_Mode					=DMA_Mode_Circular;                            //单次搬运//
	DMA_InitStructure.DMA_PeripheralBaseAddr			=((uint32_t)&(ADC3->DR));                    //外设地址//
	DMA_InitStructure.DMA_PeripheralBurst				=DMA_PeripheralBurst_Single;                 //
	DMA_InitStructure.DMA_PeripheralDataSize			=DMA_PeripheralDataSize_HalfWord;            //半字//
	DMA_InitStructure.DMA_PeripheralInc				=DMA_PeripheralInc_Disable;                  //外设地址自增失能//
	DMA_InitStructure.DMA_Priority					=DMA_Priority_High;                          //优先级高//
	
	DMA_Init(DMA2_Stream0,&DMA_InitStructure);
	DMA_Cmd(DMA2_Stream0,ENABLE);
	
}











