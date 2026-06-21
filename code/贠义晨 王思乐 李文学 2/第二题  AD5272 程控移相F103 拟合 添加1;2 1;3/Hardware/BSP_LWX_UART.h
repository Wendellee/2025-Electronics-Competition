#ifndef __BSP_LWX_UART_H__
#define __BSP_LWX_UART_H__
/*
*********************************************************************************************************
*
*	模块名称 : BSP_LWX_UART
*	文件名称 : BSP_LWX_UART.h
*	版    本 : V1.0
*	说    明 : UART1 - 3 数据包发送和接收
		数据包格式       FF AA [Page] [Function] [01] [02] [03] [04] FE 55
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ------------------------------------------- */
#include "stm32f10x.h"                 // Device header
//#include "stm32f4xx_conf.h"
#include "string.h"// AA 55 [(切换页面) , (页面上的功能), (功能上参数*5)] 55 AA
                     //2 + 1 + 1 + 5 + 2 = 11
#include "sys.h"
#include "BSP_LWX_UART.h"	
#include <stdio.h>
#include <stdarg.h> 
#include "stdio.h"
/* User Temp Include --------------------------------- */ 
//如果想串口中断接收，请不要注释以下宏定义
#define USART_REC_LEN  			200  	//定义最大接收字节数 200
#define EN_USART1_RX 			1		//使能（1）/禁止（0）串口1接收
#define USART3_REC_LEN  		200  	//定义最大接收字节数 200
#define EN_USART3_RX 			0		//使能（1）/禁止（0）串口1接收
extern uint8_t  USART_RX_BUF[USART_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern uint16_t USART_RX_STA;         		//接收状态标记	
extern uint8_t  USART3_RX_BUF[USART3_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern uint16_t USART3_RX_STA;         		//接收状态标记	
void BSP_uart_init(uint32_t bound);
void BSP_uart3_init(uint32_t bound);
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
typedef enum{//未开发
	Hex = 1,
	Str = 2
}ReceiveType;
typedef enum{//未开发
	ReceivePacketNone = 0x00,
	ReceivePacketHeader = 0xFF,
	ReceivePacketHeader1 = 0xAA,
	ReceivePacketTailer = 0xFE,
	ReceivePacketTailer1 = 0x55
}ReceiveState;
typedef enum //Page
{
	Page_Debug = 0x00, // 调试功能
	Page_one = 0x01,   // 功能1
	Page_two = 0x02,   // 功能2
	Page_three = 0x03, // 功能3
	Page_four = 0x04,  // 功能4
	Page_five = 0x05,  // 功能5
	Page_six = 0x06,   // 功能6
	Page_seven = 0x11, // 拓展1
	Page_eight = 0x22, // 拓展2
	Page_nine = 0x33   // 拓展3
}Page;
typedef enum //Function
{
	Function_Debug = 0x00, // 调试功能
	Function_one = 0x01,   // 功能1
	Function_two = 0x02,   // 功能2
	Function_three = 0x03, // 功能3
	Function_four = 0x04,  // 功能4
	Function_five = 0x05,  // 功能5
	Function_six = 0x06,   // 功能6
	Function_seven = 0x11, // 拓展1
	Function_eight = 0x22, // 拓展2
	Function_nine = 0x33,   // 拓展3
	//CD4051
	CD4051_CH0 = 0xf0,
	CD4051_CH1 = 0xf1,
	CD4051_CH2 = 0xf2,
	CD4051_CH3 = 0xf3,
	CD4051_CH4 = 0xf4,
	CD4051_CH5 = 0xf5,
	CD4051_CH6 = 0xf6,
	CD4051_CH7 = 0xf7
}Function;
/* User Extern --------------------------------------- */
//UART1 数据包
extern uint8_t Serial_TxPacket1[6];				//定义发送数据包数组，数据包格式：FF AA [Page] [Function] [01] [02] [03] [04] FE 55
extern uint8_t Serial_RxPacket1[6];				//定义接收数据包数组
extern uint8_t Serial_RxFlag1;					//定义接收数据包标志位
//UART3 数据包
extern uint8_t Serial_TxPacket3[6];				//定义发送数据包数组，数据包格式：FF AA [Page] [Function] [01] [02] [03] [04] FE 55
extern uint8_t Serial_RxPacket3[6];				//定义接收数据包数组
extern uint8_t Serial_RxFlag3;					//定义接收数据包标志位
/* User Function ------------------------------------- */
void USART1_IRQHandler(void);
void USART3_IRQHandler(void);
/* Basic --------------------------------------------- */
/**
  * 函    数：串口发送一个字节
  * 参    数：Byte 要发送的一个字节
  * 返 回 值：无
  */
void Serial_SendByte(USART_TypeDef* usart_adr,uint8_t Byte);
/**
  * 函    数：串口发送一个数组
  * 参    数：Array 要发送数组的首地址
  * 参    数：Length 要发送数组的长度
  * 返 回 值：无
  */
void Serial_SendArray(USART_TypeDef*  usart_adr,uint8_t *Array, uint16_t Length);
/**
  * 函    数：串口发送一个字符串
  * 参    数：String 要发送字符串的首地址
  * 返 回 值：无
  */
void Serial_SendString(USART_TypeDef* usart_adr,char *String);
/**
  * 函    数：次方函数（内部使用）
  * 返 回 值：返回值等于X的Y次方
  */
uint32_t Serial_Pow(uint32_t X, uint32_t Y);
/**
  * 函    数：串口发送数字
  * 参    数：Number 要发送的数字，范围：0~4294967295
  * 参    数：Length 要发送数字的长度，范围：0~10
  * 返 回 值：无
  */
void Serial_SendNumber(USART_TypeDef* usart_adr,uint32_t Number, uint8_t Length);
/**
  * 函    数：使用printf需要重定向的底层函数
  * 参    数：保持原始格式即可，无需变动
  * 返 回 值：保持原始格式即可，无需变动
  */
int my_fputc(USART_TypeDef* usart_adr,int ch, FILE *f);
/**
  * 函    数：自己封装的prinf函数
  * 参    数：format 格式化字符串
  * 参    数：... 可变的参数列表
  * 返 回 值：无
  */
void Serial_Printf(USART_TypeDef* usart_adr,char *format, ...);
/* Main ---------------------------------------------- */
uint8_t Serial_GetRxFlag1(void);
uint8_t Serial_GetRxFlag3(void);

#endif

