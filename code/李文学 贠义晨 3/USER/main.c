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
uint32_t AC_Freq = 1000000;
double AC_Ampl = 50;
uint16_t DC_Voltage = 300;
uint16_t Rt_ADC[1000];
uint32_t Uo,Ui;
double Uid,Iid;
double Av,R;
uint16_t FreqAmpl_AD[470];
double Ref_FA = 0;
double Rt_FA = 0;
uint32_t Fh = 0;
uint8_t Find_OK = 0;
double temp;
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
void AD9959_All_Init(void);
void ParamTest_thread(void);
void AmplFreq_thread(void);
void Connect_thread(void);
void StateJudge_thread(void);
void Back_thread(void);
void Main_thread(void);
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
	//Serial_Printf(USART3,"%d\r\n",527);
	delay_ms(500);//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。
	AD9959_All_Init();
	
	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(1000000);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(1000,Rt_ADC);
	
	DC1_Init();
	DC1_Set(DC_Voltage);
	
	
	while(1)
	{
		//Serial_Printf(USART1,"%d\r\n",527);
		LED_Shine(100);
		Main_thread();
	}
}


void AD9959_All_Init(void)
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	//AD9959_Set_Fre(CH1, Input_Freq);//SD载波	//设置通道0频率100000Hz
	//AD9959_Set_Fre(CH0, Input_Freq);//SD调制	//设置通道1频率100000Hz
	AD9959_Set_Fre(CH2, AC_Freq);//SM载波	//设置通道2频率100000Hz
	AD9959_Set_Fre(CH3, AC_Freq);//SM调制	//设置通道3频率100000Hz
		
	//AD9959_Set_Amp(CH1, Input_Ampl*1023/536);//SD载波 			//设置通道0幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH0, Input_Ampl*1023/532);//SD调制 			//设置通道1幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH2, (uint32_t)(AC_Ampl*1023/536));//(uint32_t)(Input_Ampl*1023/536));//SM载波			//设置通道2幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH3, (uint32_t)(AC_Ampl*1023/536));//(uint32_t)(Input_Ampl*1023/536));//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。));//SM调制 			//设置通道3幅度控制值1023，范围0~1023

	//AD9959_Set_Phase(CH1, 0);//SD载波			//设置通道0相位控制值0(0度)，范围0~16383
	//AD9959_Set_Phase(CH0, 8192);//SD调制			//设置通道1相位控制值4096(90度)，范围0~16383
	//AD9959_Set_Phase(CH2, (uint32_t)(SM_Carrier_Phase*16383.0/360.0));//SM载波			//设置通道2相位控制值8192(180度)，范围0~16383.
	AD9959_Set_Phase(CH2, 0);//SM载波			//设置通道2相位控制值819
	AD9959_Set_Phase(CH3, 8192);//SM调制	//设置通道3相位控制值12288(270度)，范围0~16383
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
}


void Main_thread(void)
{
	if(Serial_GetRxFlag1() == 1)//串口1接收消息
	{
		if(APP_UART_Page(Serial_RxPacket1[0]) == 0x00) //0x00  主界面
		{
			if(APP_UART_Function(Serial_RxPacket1[1]) == 0x01)//调节DC_Voltage
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				DC_Voltage = HexArrayToDecimal(hexArray1);
				DC1_Set(DC_Voltage);
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x02)//调节AC_Freq
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				AC_Freq = HexArrayToDecimal(hexArray1);
				AD9959_Set_Fre(CH2, AC_Freq);
				AD9959_Set_Fre(CH3, AC_Freq);
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			else if(APP_UART_Function(Serial_RxPacket1[1]) == 0x03)//调节AC_Ampl
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				AC_Ampl = HexArrayToDecimal(hexArray1);
				AD9959_Set_Amp(CH2, (uint32_t)(AC_Ampl*1023/536));
				AD9959_Set_Amp(CH3, (uint32_t)(AC_Ampl*1023/536));
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
		}
		else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x01) //0x01 电路参数测量
		{
			ParamTest_thread();
		}
		else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x02) //0x02  幅频特性曲线
		{
			AmplFreq_thread();
		}
		else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x03) //0x03 差模传输特性曲线
		{
			Connect_thread();
		}
		else if(APP_UART_Page(Serial_RxPacket1[0]) == 0x04) //0x04 电路工作状态判断
		{
			StateJudge_thread();
		}
	}
	else
	{
		IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
		for(uint16_t i = 0;i<260;i++)
		{
			//向曲线s0的通道0传输1个数据,add指令不支持跨页面
			Serial_Printf(USART1,"add rt.id,0,%d\xff\xff\xff",Rt_ADC[i]*100/4096);
		}
		delay_ms(100);
		Serial_Printf(USART1,"cle rt.id,0\xff\xff\xff");
	}
}

void ParamTest_thread(void)
{
	BSP_MULTI_ADC2_Init();
	while(1)
	{
		Uo = Get_AD2(ADC_Channel_8)*3300/4095;
		Ui = (uint32_t)(AC_Ampl);
		Av = Uo*1000/Ui;
		
		Uid = Get_AD2(ADC_Channel_9)*3300/4095;
		Uid /= 50; //10mV
		temp = (AC_Ampl-Uid)*1000;
		R = temp / Uid;
		
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x00) //0x00  主界面
			{
				BSP_ADC1_GPIO_Init();
				BSP_ADC_TIM2_Init(1000000);
				BSP_ADC1_Init();
				BSP_ADC1_DMA_Init(1000,Rt_ADC);
				ADC_Cmd(ADC2, DISABLE);//开启AD转换器	
				Back_thread();
			}
		}
		else//未接收消息
		{
			Serial_Printf(USART1,"Uo.val=%d\xff\xff\xff",Uo);
			Serial_Printf(USART1,"Ui.val=%d\xff\xff\xff",Ui);
			Serial_Printf(USART1,"Av.val=%d\xff\xff\xff",(uint16_t)(Av));
			Serial_Printf(USART1,"Uid.val=%d\xff\xff\xff",(uint32_t)(Uid));
			Serial_Printf(USART1,"Iid.val=%d\xff\xff\xff",(uint32_t)(Uid/R));
			Serial_Printf(USART1,"Rid.val=%d\xff\xff\xff",(uint32_t)R);
		}
	}
}

void AmplFreq_thread(void)//一次加2127
{
	BSP_MULTI_ADC3_Init();
	AC_Freq = 1000;
	Find_OK = 0;
	Serial_Printf(USART1,"cle ac.id,0\xff\xff\xff");
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x00) //0x00  主界面
			{
				Back_thread();
			}
		}
		else//未接收消息
		{
			if(AC_Freq >= 1000000)
			{
				AC_Freq = 1000;
			}
			for(uint16_t i = 0;i<471;i++)
			{
				Rt_FA = FreqAmpl_AD[i];
				
				if(Rt_FA < Ref_FA && Find_OK == 0)//截止频率点
				{
					Fh = AC_Freq;
					Serial_Printf(USART1,"Fh.val=%d\xff\xff\xff",Fh);
					Find_OK = 1;
				}
				
				AC_Freq += 2127;
				AD9959_Set_Fre(CH2, AC_Freq);
				AD9959_Set_Fre(CH3, AC_Freq);
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
				delay_ms(2);
				FreqAmpl_AD[i] = Get_AD3_Average(ADC_Channel_11,5)*200/4095;
				
				Ref_FA = FreqAmpl_AD[0]*0.707;
			}
			for(uint16_t i = 0;i<471;i++)
			{
				//向曲线s0的通道0传输1个数据,add指令不支持跨页面
				Serial_Printf(USART1,"add ac.id,0,%d\xff\xff\xff",FreqAmpl_AD[i]);
			}
			Find_OK = 0;
		}
	}
}

void Connect_thread(void)
{
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x00) //0x00  主界面
			{
				Back_thread();
			}
		}
		else//未接收消息
		{
			
		}
	}
}
void StateJudge_thread(void)
{
	while(1)
	{
		if(Serial_GetRxFlag1() == 1)//串口1接收消息
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x00) //0x00  主界面
			{
				Back_thread();
			}
		}
		else//未接收消息
		{
			
		}
	}
}

void Back_thread(void)
{
	while(1)
	{
		main_thread();
	}
	
}










