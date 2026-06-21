/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "BSP_RELAY.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void SignalRelay_Init(void)
{
	GPIO_InitTypeDef GPIO_Structure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE,ENABLE);
	
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
	
	GPIO_Init(GPIOE,&GPIO_Structure);
	
	GPIO_ResetBits(GPIOE,GPIO_Pin_12 | GPIO_Pin_13);
}

void SignalRelay_ON(void)
{
	GPIO_SetBits(GPIOE,GPIO_Pin_12 | GPIO_Pin_13);
}

void SignalRelay_OFF(void)
{
	GPIO_ResetBits(GPIOE,GPIO_Pin_12 | GPIO_Pin_13);
}


/* Main ---------------------------------------------- */

