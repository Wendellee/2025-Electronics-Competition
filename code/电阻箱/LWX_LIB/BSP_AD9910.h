/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
#ifndef __BSP_AD9910_H
#define __BSP_AD9910_H
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "Delay.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
//Pin Configure
#define AD9910_MRT_Set (GPIO_SetBits(GPIOB,GPIO_Pin_13))         
#define AD9910_MRT_Clr (GPIO_ResetBits(GPIOB,GPIO_Pin_13))

#define AD9910_CSN_Set (GPIO_SetBits(GPIOB,GPIO_Pin_12))         
#define AD9910_CSN_Clr (GPIO_ResetBits(GPIOB,GPIO_Pin_12))

#define AD9910_SCK_Set (GPIO_SetBits(GPIOB,GPIO_Pin_15))         
#define AD9910_SCK_Clr (GPIO_ResetBits(GPIOB,GPIO_Pin_15))

#define AD9910_SDI_Set (GPIO_SetBits(GPIOB,GPIO_Pin_14))         
#define AD9910_SDI_Clr (GPIO_ResetBits(GPIOB,GPIO_Pin_14))

#define AD9910_IUP_Set (GPIO_SetBits(GPIOD,GPIO_Pin_9))         
#define AD9910_IUP_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_9))

#define AD9910_DRH_Set (GPIO_SetBits(GPIOD,GPIO_Pin_8))         
#define AD9910_DRH_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_8))

#define AD9910_DRC_Set (GPIO_SetBits(GPIOD,GPIO_Pin_11))         
#define AD9910_DRC_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_11))

#define AD9910_PF0_Set (GPIO_SetBits(GPIOD,GPIO_Pin_12))         
#define AD9910_PF0_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_12))

#define AD9910_PF1_Set (GPIO_SetBits(GPIOD,GPIO_Pin_15))         
#define AD9910_PF1_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_15))

#define AD9910_PF2_Set (GPIO_SetBits(GPIOD,GPIO_Pin_14))         
#define AD9910_PF2_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_14))

#define AD9910_OSK_Set (GPIO_SetBits(GPIOD,GPIO_Pin_13))      
#define AD9910_OSK_Clr (GPIO_ResetBits(GPIOD,GPIO_Pin_13))

// #define AD9910_TE_Set (GPIO_SetBits(GPIOA,GPIO_Pin_13))         
// #define AD9910_TE_Clr (GPIO_ResetBits(GPIOA,GPIO_Pin_15))

// #define AD9910_PC_Set (GPIO_SetBits(GPIOA,GPIO_Pin_14))         
// #define AD9910_PC_Clr (GPIO_ResetBits(GPIOA,GPIO_Pin_14))
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
extern void GPIO_Init_AD9910(void);

extern void Write_8bit(u8 dat);
extern void Write_32bit(u32 dat)	;

extern void AD9910_Init(void);

extern void AD9910_Singal_Profile_Init(void);
extern void AD9910_Singal_Profile_Set(u8 addr,u32 Freq,u16 Amp ,u16 Pha);
/* Main ---------------------------------------------- */















//Ended of FILE
#endif
