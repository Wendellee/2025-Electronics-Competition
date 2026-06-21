/*
*********************************************************************************************************
*
*	模块名称 : BSP_AD9850
*	文件名称 : BSP_AD9850.c
*	版    本 : V1.0
*	说    明 : 控制AD9850
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-11-24  Wendell Lee
*
*********************************************************************************************************
*/
#ifndef BSP_AD9850_H
#define BSP_AD9850_H
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "delay.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/*
 * DDS_9850.h
 *
 *  Created on: 2024年11月19日
 *      Author: 李文学
 */
/*选择数据通信方式，只能选择一个*/
#define MODE_SEIAL   //串行模式
//#define MODE_PARALLEL  //并行模式（在这里就已经确定使用并行模式了）

#define AD9850_SYSTEM_COLCK     125000000  //AD9850外接125MHZ的晶振

///* AD9850 控制和数据引脚定义 */
#define AD9850_CONTROL_PORT  GPIOB  //通过GPIOA向AD9850输入控制信号
#define AD9850_FQUD   GPIO_Pin_12
#define AD9850_WCLK   GPIO_Pin_13
#define AD9850_RST    GPIO_Pin_14
#define AD9850_DATA   GPIO_Pin_15

#ifdef MODE_PARALLEL  //并行模式数据口0~7（接GPIOB的低8位）
//#define AD9850_DATA_PORT  GPIOB
#endif

#ifdef MODE_SEIAL   //串行模式数据口

#define AD9850_DATA_Write_1     GPIO_SetBits(AD9850_CONTROL_PORT,AD9850_DATA)
#define AD9850_DATA_Write_0     GPIO_ResetBits(AD9850_CONTROL_PORT,AD9850_DATA)


#define AD9850_WCLK_SET    GPIO_SetBits(AD9850_CONTROL_PORT,AD9850_WCLK)
#define AD9850_WCLK_CLR    GPIO_ResetBits(AD9850_CONTROL_PORT,AD9850_WCLK)
#define AD9850_FQUD_SET    GPIO_SetBits(AD9850_CONTROL_PORT,AD9850_FQUD)
#define AD9850_FQUD_CLR    GPIO_ResetBits(AD9850_CONTROL_PORT,AD9850_FQUD)
#define AD9850_RST_SET     GPIO_SetBits(AD9850_CONTROL_PORT,AD9850_RST)
#define AD9850_RST_CLR     GPIO_ResetBits(AD9850_CONTROL_PORT,AD9850_RST)

#endif
/* 串行模式操作函数 */
#ifdef MODE_SEIAL
extern void AD9850_Reset_Sreial(void) ;
extern void AD9850_Write_Serial(unsigned char W0,unsigned long freq) ;
#endif

/* 并行模式操作函数 */
#ifdef MODE_PARALLEL
extern void AD9850_Reset_Parallel(void) ;
extern void AD9850_Write_Parallel(unsigned char W0,unsigned long freq) ;
#endif

extern void Init_AD9850(void) ;
/* Main ---------------------------------------------- */
//Init_AD9850();
// AD9850_Write_Serial(0x00,FREQ);




#endif 







