#ifndef __BSP_LWX_FREQ_H
#define __BSP_LWX_FREQ_H
//----------------------------
#define PLAN_A  1 ////TIM4负责计时  TIM3负责技术 PA1 0-131 070Hz
#define PLAN_B  0 ////TIM4负责计时  TIM3负责计数 PD2 0- 65 535Hz

                                                              
#define TIM5_IRQN_Init 0


//----------------------------
void TIM4_Int_Init(void);
void TIM5_CH1_Cap(void);


//------------------------------
void Freq_TIM_Init(void);



//------------------------

//------------------------

#endif


