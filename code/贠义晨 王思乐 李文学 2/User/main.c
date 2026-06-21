/* Include */
#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "IIC_SCCB.h"
#include "OPO2220BA.h" 
#include "BSP_LWX_UART.h"
#include "APP_LWX_UART.h"
#include "BSP_CD4051.h"
#include "LED.h"

void AD5272_A_Init(void);
void AD5272_B_Init(void);
void Set_AD5272(double A,double B);


unsigned char hexArray1[4];
double A,B;

uint16_t R = 0;
int main(void)
{
	BSP_uart_init(115200);
	LED_Init();
	CD4051_Init();
	AD5272_A_Init();
	AD5272_B_Init();
	//B
//		Delay_ms(10);
//		AD5272_ENABLE_UPDATE1;
//		Delay_ms(10);
//		AD5272WriteRDAC1(256);
//		//Delay_ms(20);
//		//A
//		Delay_ms(10);
//		AD5272_ENABLE_UPDATE;
//		Delay_ms(10);
//		AD5272WriteRDAC(1023);
	while(0)
	{
		//B
//		Delay_ms(10);
//		AD5272_ENABLE_UPDATE1;
//		Delay_ms(10);
//		AD5272WriteRDAC1(256);
		//Delay_ms(20);
		//A
		Delay_ms(10);
		AD5272_ENABLE_UPDATE;
		Delay_ms(10);
		AD5272WriteRDAC(R);
		
		Delay_ms(100);
		R+=1;
	}
	
	
	while(1)
	{
//		Serial_Printf(USART1,"AD5272_A_View.val=%d\xff\xff\xff",5272);
//		Serial_Printf(USART1,"AD5272_B_View.val=%d\xff\xff\xff",2752);
		if(Serial_GetRxFlag1() == 1)
		{
//			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x02)//B
//			{
//				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
//				A = HexArrayToDecimal(hexArray1);
//				
//				A = A*0.02048;
//				Delay_ms(10);
//				AD5272_ENABLE_UPDATE1;
//				Delay_ms(10);
//				AD5272WriteRDAC1((uint16_t)A);
//				
//				Serial_Printf(USART1,"AD5272_A_View.val=%d\xff\xff\xff",(uint16_t)(A*48.828125));
//			}
			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x01)//A
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				R = HexArrayToDecimal(hexArray1);
				Delay_ms(10);
				AD5272_ENABLE_UPDATE;
				Delay_ms(10);
				AD5272WriteRDAC((uint16_t)R);
				//Serial_Printf(USART1,"AD5272_B_View.val=%d\xff\xff\xff",(uint16_t)(B*48.828125));
			}
		}
	}
	
	//MAIN_Initialize_from_Saved_Settings(); 
}


void AD5272_A_Init(void)
{
	IIC_GPIO_Init();
	AD5272Init();
	AD5272WriteRDAC(11);
	unsigned char start[] = {0x07 << 2, 0x02};
	AD5272WriteByte(start);
	start[1] = AD5272_CMD_READ_CNTR << 2;
	start[0] = 0xff;
	//int i = 1; 
//	while (1)
//	{
//		i++;
//		Delay_ms(10);
//		AD5272_ENABLE_UPDATE;
//		Delay_ms(10);
//		AD5272WriteRDAC(i);
//		// AD5272ReadRDAC();
//	}
}

void AD5272_B_Init(void)
{
	IIC_GPIO_Init1();
	AD5272Init1();
	AD5272WriteRDAC1(11);
	unsigned char start[] = {0x07 << 2, 0x02};
	AD5272WriteByte1(start);
	start[1] = AD5272_CMD_READ_CNTR << 2;
	start[0] = 0xff;
	//int i = 1; 
//	while (1)
//	{
//		i++;
//		Delay_ms(10);
//		AD5272_ENABLE_UPDATE1;
//		Delay_ms(10);
//		AD5272WriteRDAC1(i);
//		// AD5272ReadRDAC();
//	}
}

void Set_AD5272(double A,double B)
{
	//B
	A = A*0.02048;
	B = B*0.02048;
	
	Delay_ms(10);
	AD5272_ENABLE_UPDATE1;
	Delay_ms(10);
	AD5272WriteRDAC1(A);
	
	//Delay_ms(1000);
	//A
	Delay_ms(10);
	AD5272_ENABLE_UPDATE;
	Delay_ms(10);
	AD5272WriteRDAC(B);
}

