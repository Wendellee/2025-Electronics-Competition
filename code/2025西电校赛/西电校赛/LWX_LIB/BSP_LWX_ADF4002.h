#ifndef __BSP_LWX_ADF4002_H
#define __BSP_LWX_ADF4002_H

#include "stm32f4xx.h"


#define R_Address 0X000000
#define N_Address 0X000001
#define F_Address 0X000002
#define I_Address 0X000003
#define Pre_R 0X000000          //X000,0000,DAT(14),00
#define Pre_N 0X000000          //XX0,DAT(13),XXXXXX,01
 

#define PLL_SCK_GPIO_Port    GPIOC
#define PLL_SDI_GPIO_Port    GPIOC
#define PLL_SEN_GPIO_Port    GPIOC
#define PLL_SCK_Pin          GPIO_Pin_8
#define PLL_SDI_Pin          GPIO_Pin_10
#define PLL_SEN_Pin          GPIO_Pin_12

#define PLL_SCK_0 (GPIO_ResetBits(PLL_SCK_GPIO_Port, PLL_SCK_Pin))
#define PLL_SCK_1 (GPIO_SetBits(PLL_SCK_GPIO_Port, PLL_SCK_Pin))
#define PLL_SDI_0 (GPIO_ResetBits(PLL_SDI_GPIO_Port, PLL_SDI_Pin))
#define PLL_SDI_1 (GPIO_SetBits(PLL_SDI_GPIO_Port, PLL_SDI_Pin))
#define PLL_SEN_0 (GPIO_ResetBits(PLL_SEN_GPIO_Port, PLL_SEN_Pin))
#define PLL_SEN_1 (GPIO_SetBits(PLL_SEN_GPIO_Port, PLL_SEN_Pin))
 
void InitADF4002(void);
void Delay(unsigned int z);
void DelayMs(void);
void SendDataPll(unsigned long int Data);
 
void RDivideTest(uint16_t RData);
void NDivideTest(uint16_t NData);





#endif
