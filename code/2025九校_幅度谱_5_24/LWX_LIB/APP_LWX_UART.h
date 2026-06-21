#ifndef __APP_LWX_UART_H
#define __APP_LWX_UART_H
/*
*********************************************************************************************************
*
*	模块名称 : APP_LWX_UART
*	文件名称 : APP_LWX_UART.h
*	版    本 : V1.0
*	说    明 : UART1 - 3  数据包发送和接收
		数据包格式       FF AA [Page] [Function] [01] [02] [03] [04] FE 55
		配套application应用程序
*	修改记录 :
*		版本号  日期         作者
*		V1.0    2024-09-09  Wendell Lee
*
*********************************************************************************************************
*/
/* Include ------------------------------------------- */
#include "stm32f4xx.h"                  // Device header 
#include "BSP_LWX_UART.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
long HexArrayToDecimal(unsigned char hexArray[4]);
uint8_t APP_UART_Page(unsigned char Input);
uint8_t APP_UART_Function(unsigned char Input);
/* Main ---------------------------------------------- */




#endif


