/* Introduce ----------------------------------------- *
	VET6初始化代码
	包含DSP库
	可用延时操作
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"
/* User Temp Include --------------------------------- */
#include "LED.h"//PC0 为VET6 LED
/* LWX BSP Driver Lib -------------------------------- */
#include "DSP_LWX_FFT.h"
#include "BSP_LWX_DDS.h"
#include "BSP_LWX_DC.h"
#include <stdio.h.>
#include <time.h>
#include <stdlib.h>
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
/* Main ---------------------------------------------- */
uint16_t test[30000];
uint16_t test1[30000];

int main(void)
{
	delay_init(168);
	uart_init(115200);
	LED_Init(); 
	GPIO_SetBits(GPIOC,GPIO_Pin_0);  //PG7输出低电平
//	UserDAC_InitTypeDef UserDAC_1,UserDAC_2;
//	UserDAC_1 = UserDAC_Config(User_SelectDAC1,UserWave_Squ);
//	UserDAC_2 = UserDAC_Config(User_SelectDAC2,UserWave_Squ);
//	UserDAC_Init(&UserDAC_1,test);
//	UserDAC_Init(&UserDAC_2,test1);
//	
//	
//	UserWave_InitTypeDef User_Wave1,User_Wave2;//定义结构体参数
//	User_Wave1 = UserWave_Config(3000,0,1000,50,0);//获取数据
//	User_Wave2 = UserWave_Config(3000,0,1000,50,0);//获取数据 
//	UserDAC_Set(&UserDAC_1,&User_Wave1,test);//赋值
//	UserDAC_Set(&UserDAC_2,&User_Wave2,test1);//赋值
	
	UserDAC1_Init(test);
	UserDAC2_Init(test1);
	
	//srand((unsigned)time(NULL));
	//WaveRand(test,30000);
	//HeartWaveX(test,30000);
	//HeartWaveY(test1,30000);
	Wave_Sin(test,30000,1000,100,1000,50,0);
	//Wave_Squ(test1,30000,3200,100,10000,50,3);
	//DC12_Init();
	while(1)
	{
		//DC12_Set(1000,2000);
//		Wave_Sin(test,30000,3000,100,1000,50,0);
//		Wave_Sin(test1,30000,3000,100,1000,50,0);
//		delay_ms(1000);
//		Wave_Sin(test,30000,3000,100,1000,50,10);
//		Wave_Sin(test1,30000,3000,100,1000,50,10);
//		delay_ms(1000);
//		Wave_Sin(test,30000,3000,100,1000,50,20);
//		Wave_Sin(test1,30000,3000,100,1000,50,20);
//		delay_ms(1000);
		
//		Usin();
//		delay_ms(7000);
//		Usqu();
//		delay_ms(7000);
//		Utri();
//		delay_ms(7000);
	}
}

