/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "BSP_LWX_DDS.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/* Main ---------------------------------------------- */
void BSP_DAC_GPIO_Init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF;         //GPIO为复用模式//
	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;       //推挽输出//
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_5|GPIO_Pin_4;
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;     //不上拉//
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_100MHz;   //100MHZ//
	
	GPIO_Init(GPIOA,&GPIO_InitStructure);
}
void BSP_DAC_TIM7_Init(uint32_t DAC_ArrayLength)
{
		TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//	TIM_OCInitTypeDef TIM_OCInitStructure;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7,ENABLE);
	
	TIM_InternalClockConfig(TIM7);                                 //内部时钟源选择(84M) 高级定时器为168M//
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;      //不分频//
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;  //向上计数//
	TIM_TimeBaseInitStructure.TIM_Period= (840000/DAC_ArrayLength) -1;                    //arr//
	TIM_TimeBaseInitStructure.TIM_Prescaler=0x0;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM7,&TIM_TimeBaseInitStructure);
	
   //*****OC输出PWM同103，要有GPIO的引脚复用*******//
//	TIM_OCInitStructure.TIM_OCMode=TIM_OCMode_PWM1;
//	TIM_OCInitStructure.TIM_OCPolarity=TIM_OCPolarity_High;
//	TIM_OCInitStructure.TIM_OutputState=TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_Pulse=30;
//	TIM_OC2Init(TIM2,&TIM_OCInitStructure);
//	TIM_CtrlPWMOutputs(TIM2,ENABLE);
//	
//	TIM_DMAConfig(TIM2,TIM_DMABase_CR2,10000);
//	TIM_DMACmd(TIM2,TIM_DMA_Update,ENABLE);
	TIM_SelectOutputTrigger(TIM7,TIM_TRGOSource_Update);
	TIM_Cmd(TIM7,ENABLE);
}
void BSP_DAC1_Init(void)
{
	DAC_InitTypeDef DAC_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC,ENABLE);
	
	DAC_InitStructure.DAC_LFSRUnmask_TriangleAmplitude=DAC_LFSRUnmask_Bit0;
	DAC_InitStructure.DAC_OutputBuffer=DAC_OutputBuffer_Disable;
	DAC_InitStructure.DAC_Trigger=DAC_Trigger_T7_TRGO;
	DAC_InitStructure.DAC_WaveGeneration=DAC_WaveGeneration_None;
	
	DAC_Init(DAC_Channel_1,&DAC_InitStructure);
	DAC_DMACmd(DAC_Channel_1,ENABLE);
	DAC_Cmd(DAC_Channel_1,ENABLE);
}
void BSP_DAC2_Init(void)
{
	DAC_InitTypeDef DAC_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC,ENABLE);
	
	DAC_InitStructure.DAC_LFSRUnmask_TriangleAmplitude=DAC_LFSRUnmask_Bit0;
	DAC_InitStructure.DAC_OutputBuffer=DAC_OutputBuffer_Disable;
	DAC_InitStructure.DAC_Trigger=DAC_Trigger_T7_TRGO;
	DAC_InitStructure.DAC_WaveGeneration=DAC_WaveGeneration_None;
	
	DAC_Init(DAC_Channel_2,&DAC_InitStructure);
	DAC_DMACmd(DAC_Channel_2,ENABLE);
	DAC_Cmd(DAC_Channel_2,ENABLE);
}
void BSP_DAC1_DMA_Init(uint16_t Size,uint16_t *DAC1_Array)
{
	DMA_InitTypeDef DMA_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1,ENABLE);
	
	DMA_DeInit(DMA1_Stream5);//DAC1                                //DMA的数据流（有8个数据流，每个数据流有8个通道）//     
	DMA_InitStructure.DMA_BufferSize=Size;
	DMA_InitStructure.DMA_Channel=DMA_Channel_7;
	DMA_InitStructure.DMA_DIR=DMA_DIR_MemoryToPeripheral;
	DMA_InitStructure.DMA_FIFOMode=DMA_FIFOMode_Disable;     //FIFO模式 若失能则为直连模式//
	DMA_InitStructure.DMA_FIFOThreshold=DMA_FIFOThreshold_HalfFull;
	DMA_InitStructure.DMA_Memory0BaseAddr=(uint32_t)DAC1_Array;
	DMA_InitStructure.DMA_MemoryBurst=DMA_MemoryBurst_Single;
	DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_HalfWord;
	DMA_InitStructure.DMA_MemoryInc=DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_Mode=DMA_Mode_Circular;
	DMA_InitStructure.DMA_PeripheralBaseAddr=(uint32_t)&(DAC->DHR12R1);            //(uint32_t)&(DAC->DHR12R1)//
	DMA_InitStructure.DMA_PeripheralBurst=DMA_PeripheralBurst_Single;
	DMA_InitStructure.DMA_PeripheralDataSize=DMA_PeripheralDataSize_HalfWord;
	DMA_InitStructure.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_Priority=DMA_Priority_High;
	
	DMA_Init(DMA1_Stream5,&DMA_InitStructure);
	
	DMA_Cmd(DMA1_Stream5,ENABLE);
}
void BSP_DAC2_DMA_Init(uint16_t Size,uint16_t *DAC2_Array)
{
	DMA_InitTypeDef DMA_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1,ENABLE);
	
	DMA_DeInit(DMA1_Stream6);//DAC2                                //DMA的数据流（有8个数据流，每个数据流有8个通道）//     
	DMA_InitStructure.DMA_BufferSize=Size;
	DMA_InitStructure.DMA_Channel=DMA_Channel_7;
	DMA_InitStructure.DMA_DIR=DMA_DIR_MemoryToPeripheral;
	DMA_InitStructure.DMA_FIFOMode=DMA_FIFOMode_Disable;     //FIFO模式 若失能则为直连模式//
	DMA_InitStructure.DMA_FIFOThreshold=DMA_FIFOThreshold_HalfFull;
	DMA_InitStructure.DMA_Memory0BaseAddr=(uint32_t)DAC2_Array;
	DMA_InitStructure.DMA_MemoryBurst=DMA_MemoryBurst_Single;
	DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_HalfWord;
	DMA_InitStructure.DMA_MemoryInc=DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_Mode=DMA_Mode_Circular;
	DMA_InitStructure.DMA_PeripheralBaseAddr=(uint32_t)&(DAC->DHR12R2);            //(uint32_t)&(DAC->DHR12R1)//
	DMA_InitStructure.DMA_PeripheralBurst=DMA_PeripheralBurst_Single;
	DMA_InitStructure.DMA_PeripheralDataSize=DMA_PeripheralDataSize_HalfWord;
	DMA_InitStructure.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_Priority=DMA_Priority_High;
	
	DMA_Init(DMA1_Stream6,&DMA_InitStructure);
	
	DMA_Cmd(DMA1_Stream6,ENABLE);
}
void WaveRand(uint16_t *DAC_Array, uint16_t Size)
{
	uint16_t i;
	for(i = 0;i < Size ;i++)
	{
		DAC_Array[i] = rand() % 4096; 
	}
}
void HeartWaveX(uint16_t *DAC_Array,uint16_t Size)
{
	uint16_t i;
	for(i = 0;i < Size ;i++)
	{
		DAC_Array[i] =160*(sin(2.0 * 3.1415926 * i/ Size * 10)) * (sin(2.0 * 3.1415926 * i/ Size * 10)) * (sin(2.0 * 3.1415926 * i/ Size * 10)) + 2048;//SIN(2*PI()*A2/256)
	}
}
void HeartWaveY(uint16_t *DAC_Array,uint16_t Size)
{
	uint16_t i;
	for(i = 0;i < Size ;i++)
	{
		DAC_Array[i] =130*(cos(2.0 * 3.1415926 * i/ Size * 10) +1) - 50*(cos(2.0 * 3.1415926 * i/ Size * 20) +1)- 20*(cos(2.0 * 3.1415926 * i/ Size * 30) +1) - 10*(cos(2.0 * 3.1415926 * i/ Size * 40) +1)  + 2048 ;//SIN(2*PI()*A2/256)
	}
}
void Wave_Sin(uint16_t *DAC_Array,uint16_t Size,uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase)
{
	uint16_t i;
	freq = freq/100;
	for(i = 0;i < Size ;i++)
	{
		DAC_Array[i] =((ampl*4095/3300) / 2) * (sin(2.0 * 3.1415926 * ( i + phase)/ Size * freq) +1) + (offset * 4095 / 3300);//SIN(2*PI()*A2/256)
	}
}

void Wave_Squ(uint16_t *DAC_Array,uint16_t Size,uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase)
{
	uint16_t DAC_dian = 30000;
	freq = freq / 100;
	
	float zona,zonb;
	int c = 0;
	uint16_t i,Arri = 0;
	
	phase = phase % Size;
	ampl = ampl * 4095 / 3300 ;
	for(i = 0,Arri = phase;i < DAC_dian;i++,Arri++)
	{
		zona = i;
		zonb = DAC_dian/1.0/freq;
		zona*=1000;
		zonb*=1000;
		c=(int)zona%(int)zonb;
		zona=(float)c/1000;
		if(Arri == DAC_dian)
		{
			Arri = 0;
		}
		if(zona >= DAC_dian/1.0/freq/2)
		{
			DAC_Array[Arri] = ampl;
		}
			else
		{
			DAC_Array[Arri] = 0;
		}
	}
}

void Wave_Tri(uint16_t *DAC_Array,uint16_t Size,uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase)
{
	uint16_t  DAC_dian = Size;

		freq = freq/100;
		uint16_t i,Arri = 0;
    float zhenl,value =0,value_F;
    float zona,zonb;
    int c = 0;
    // uint16_t DAC_Channel1_Data1[20];
    phase = phase/DAC_dian;
    ampl = ampl *4095 /3300;
    zhenl = ampl*2/(DAC_dian/freq);
    for(i = 0,Arri = phase;i < DAC_dian;i++,Arri++){
      zona =  i;
      zonb = DAC_dian/1.0/freq;
      zona*=1000;
      zonb*=1000;
      c=(int)zona%(int)zonb;
      zona=(float)c/1000;
      if(Arri == DAC_dian){
        Arri = 0;
      }
      // printf("%f\r\n", DAC_dian/1.0/BUJI/2);
      // printf("zona;%f\r\n", zona);
      if(zona >= DAC_dian/1.0/freq/2){
        if(value<0){
          value = 0;
        }
        if(value>ampl){
          value=ampl;
        }
        value_F = value;
        DAC_Array[Arri] = value_F;
        value -= zhenl;
      }else{
        if(value<0){
          value = 0;
        }
        if(value>ampl){
          value=ampl;
        }
        value_F = value;
        DAC_Array[Arri] = value_F;
        value += zhenl;
      }
    }
}

void UserDAC1_Init(uint16_t *Input)
{
	BSP_DAC_GPIO_Init();
	BSP_DAC_TIM7_Init(30000);
	BSP_DAC1_Init();
	BSP_DAC1_DMA_Init(30000,Input);
}
void UserDAC2_Init(uint16_t *Input)
{
	BSP_DAC_GPIO_Init();
	BSP_DAC_TIM7_Init(30000);
	BSP_DAC2_Init();
	BSP_DAC2_DMA_Init(30000,Input);
}
