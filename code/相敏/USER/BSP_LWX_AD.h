#ifndef BSP_LWX_AD
#define BSP_LWX_AD


#define DATA 2048
extern double BSP_G_AD_A[DATA];//__attribute__((at(0X68000000)));
extern double BSP_G_AD_B[DATA];
extern double BSP_G_AD_C[DATA];

//PLAN A  Fs = 1Mhz ContinueConversion 10000 Point
void BSP_ADC1_GPIO_Init(void);
void BSP_TIM2_Init(void);
void BSP_ADC1_Init(void);
void BSP_ADC1_DMA_Init(uint16_t BUFFER_SIZE);
void BSP_ADC1_All_SETUP(void);

//PLAN B  Fs = 1Mhz ContinueConversion 10000 Point
void BSP_ADC2_GPIO_Init(void);
//void BSP_TIM2_Init(void);
void BSP_ADC2_Init(void);
void BSP_ADC2_DMA_Init(uint16_t BUFFER_SIZE);
void BSP_ADC2_All_SETUP(void);

//PLAN C  Fs = 1Mhz ContinueConversion 10000 Point
void BSP_ADC3_GPIO_Init(void);
//void BSP_TIM2_Init(void);
void BSP_ADC3_Init(void);
void BSP_ADC3_DMA_Init(uint16_t BUFFER_SIZE);
void BSP_ADC3_All_SETUP(void);

//PLAN D 
//-------------------------	
#define INPUT_POINT  32768
void ADC_GPIO_Init(void);
void TIM3_Init(uint16_t ARR,uint16_t PSC);
void ADC1_Init(void);
void ADC_DMA_Init(uint16_t *ARRAY,uint16_t POINT);

void ADC_All_Init(uint16_t ARR,uint16_t PSC,uint16_t *ARRAY,uint16_t POINT);
//--------------------------	
//2024.7.3ÐÞ¸Ä




#endif


