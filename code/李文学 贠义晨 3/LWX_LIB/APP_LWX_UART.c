/*
*********************************************************************************************************
*
*	模块名称 : APP_LWX_UART
*	文件名称 : APP_LWX_UART.c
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
#include "APP_LWX_UART.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
long HexArrayToDecimal(unsigned char hexArray[4])
{//16进制 转 10 进制
	long decimalValue = 0;
	long decimalValue0 = 0;
	long decimalValue1 = 0;
	long decimalValue2 = 0;
    decimalValue0 =(int)hexArray [0]  << 24;
    decimalValue1 = (int)hexArray[1]  << 16; // 左移8位
    decimalValue2 = (int)hexArray[2]  << 8;
    decimalValue=decimalValue0+decimalValue1+decimalValue2;
    decimalValue += hexArray[3];
    return decimalValue;
}

uint8_t APP_UART_Page(unsigned char Input)
{
	uint8_t Output;
	if(Input == Page_Debug)//0x00  主界面
	{
		Output = 0x00;
	}else if(Input == Page_one)//0x01 电路参数测量
	{
		Output = 0x01;
	}else if(Input == Page_two)//0x02  幅频特性曲线
	{
		Output = 0x02;
	}else if(Input == Page_three)//0x03 差模传输特性曲线
	{
		Output = 0x03;
	}else if(Input == Page_four)//0x04 电路工作状态判断
	{
		Output = 0x04;
	}
	return Output;
}
uint8_t APP_UART_Function(unsigned char Input)
{
	uint8_t Output = 0x00;
	if(Input == Function_Debug)//0x00
	{
		Output = 0x00;
	}else if(Input == Function_one)//0x01 方波频率
	{
		Output = 0x01;
	}else if(Input == Function_two)//0x02 方波幅值
	{
		Output = 0x02;
	}else if(Input == Function_three)//0x01 正弦波频率
	{
		Output = 0x03;
	}else if(Input == Function_four)//0x02 正弦波幅值
	{
		Output = 0x04;
	}
	return Output;
}

/* Main ---------------------------------------------- */
