/* Introduce ----------------------------------------- *
	ZGT6初始化代码
	包含DSP库
	可用延时操作
	包含SRAM
	三路FFT采集分析
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"
#include "sram.h"
#include "FFTInc.h"
/* User Temp Include --------------------------------- */
#include "LED.h"
/* LWX BSP Driver Lib -------------------------------- */
#include "BSP_LWX_LIB.h"
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
float R_Impedance, realData, imageData;	//所夹持电阻的阻值，实部数据，虚部数据
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/* Main ---------------------------------------------- */
int main(void)
{
	//Serial_Printf(USART3,"");
	delay_init(168);
	FSMC_SRAM_Init();
	LED_Init();
	BSP_uart_init(115200);
	BSP_uart3_init(115200);
	//BSP_MULTI_ADC3_Init();
//	//Uart demo
	// Serial_Printf(USART3,"%d\r\n",527);
	//Ini_I2c();

	//注意：
//AD5933模块默认适合测量测量5.1K-10M电阻，需测量更小电阻时，自身驱动能力不足，需要使用外部运放电路增强驱动能力，从而测量小于5.1K的小电阻
//测量大于或小于5.1K的电阻时，需更改模块上跳线帽位置
//接法1，测量大于5.1K( 5.1K-10M)电阻时,用跳线帽将模块上排针P6的1、2连接，P6的3,4断开，P5的1,2断开；(至interface.H中打开宏定义#define _DEF_RSBIGGER5K		1)
//接法2，测量小于5.1K(100R-5.1K)电阻时,用跳线帽将模块上排针P6的1、2断开，P6的3,4连接，P5的1,2连接；(至interface.H中打开宏定义#define _DEF_RSBIGGER5K		0)
	
	// #if _DEF_RSBIGGER5K == 1								//至interface.H中打开此宏定义，按其注释连接跳线帽，可测量较大电阻
	// LCD_Show_CEStr(0,0,(u8*)"5K<电阻测量<5M  ");
	// #elif DEF_RSBIGGER5K == 0								//至interface.H中打开此宏定义，按其注释连接跳线帽，可测量较小电阻
	// LCD_Show_CEStr(0,0,"100R<电阻测量<8K");
	// #endif


	while(1)
	{
		DA5933_Get_RsRealImage(&R_Impedance, &realData, &imageData);	//测量所夹持电阻的阻值，及实部数据，虚部数据
		Serial_Printf(USART1,"%lf\r,%lf\r,%lf\r\n",R_Impedance,realData,imageData);
		// LED_Shine(100);
		
		
	}
}




