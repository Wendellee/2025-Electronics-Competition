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
	if(Input == Page_Debug)//0x00
	{
		Output = 0x00;
	}else if(Input == Page_one)//0x01 产生波形
	{
		Output = 0x01;
	}else if(Input == Page_two)//0x02 采集计算
	{
		Output = 0x02;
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
	//CD4051
	if(Input == CD4051_CH0)
	{
		Output = 0xf0;
	}else if(Input == CD4051_CH1)
	{
		Output = 0xf1;
	}else if(Input == CD4051_CH2)
	{
		Output = 0xf2;
	}else if(Input == CD4051_CH3)
	{
		Output = 0xf3;
	}else if(Input == CD4051_CH4)
	{
		Output = 0xf4;
	}else if(Input == CD4051_CH5)
	{
		Output = 0xf5;
	}else if(Input == CD4051_CH6)
	{
		Output = 0xf6;
	}else if(Input == CD4051_CH7)
	{
		Output = 0xf7;
	}
	//AD5272
	if(Input == 0xa1)
	{
		Output = 0xa1;
	}else if(Input == 0xa2)
	{
		Output = 0xa2;
	}else if(Input == 0xa3)
	{
		Output = 0xa3;
	}else if(Input == 0xa4)
	{
		Output = 0xa4;
	}else if(Input == 0xa5)
	{
		Output = 0xa5;
	}else if(Input == 0xa6)
	{
		Output = 0xa6;
	}else if(Input == 0xa7)
	{
		Output = 0xa7;
	}else if(Input == 0xa8)
	{
		Output = 0xa8;
	}else if(Input == 0xa9)
	{
		Output = 0xa9;
	}else if(Input == 0xaa)
	{
		Output = 0xaa;
	}else if(Input == 0xab)
	{
		Output = 0xab;
	}else if(Input == 0xac)
	{
		Output = 0xac;
	}
	else if(Input == 0xad)
	{
		Output = 0xad;
	}else if(Input == 0xae)
	{
		Output = 0xae;
	}else if(Input == 0xaf)
	{
		Output = 0xaf;
	}
	return Output;
}

/* Main ---------------------------------------------- */
