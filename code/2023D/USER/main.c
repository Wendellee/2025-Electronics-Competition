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
#include "am_demodulate.h"
/* User Define --------------------------------------- */
const uint32_t adc_samplerate = 500000; //ADC采样率
#define adc_samplePoint 10000 //ADC采样点数
typedef enum module_type
{
	am = 0,
	fm = 1,
	ask = 2,
	fsk = 3,
	psk = 4,
	cw = 5
} module_type_t;

typedef enum theard_type
{
	none = 0, //未开发
	anolog = 1, //模拟线程
	digital = 2, //数字线程
} theard_type_t;
#define  debug_uart  USART1
#define  hmi_uart 	 USART3
/* User Variable ------------------------------------- */
//ADC采样数组
uint16_t AD_modulate_signal[adc_samplePoint];//__attribute__((at(0X68000000)));
uint16_t AD_lowfreq_signal[adc_samplePoint];//__attribute__((at(0x68020000)));
//fft运算数组
float32_t FFT_Out_modulate_signal[MAX_FFT_N];//__attribute__((at(0X68040000)));
float32_t FFT_Out_lowfreq_signal[MAX_FFT_N];//__attribute__((at(0X68060000)));
double ma = 0;//调幅度 
double mf = 0;//调频度 
double h = 0;//移频键控系数 h
uint32_t F = 0; //调制信号频率
uint32_t Rc = 0;//码元速率
uint32_t delta_fmax = 0;//最大频偏



uint8_t freq_point_cnt;//频点数
uint16_t fm_modulefreq = 0;
uint32_t freq_point[13];
uint32_t freq_ampl[13];

uint16_t tmax = 0;
uint16_t tmin = 65535;

uint16_t rms = 0;

uint32_t fpga_data;

uint16_t  carrier_ampl;
uint16_t  carrier_index_extern;
uint32_t  FreqDiff;

uint8_t fsk_flag = 0;
uint8_t fm_flag = 0;
/* User Extern --------------------------------------- */

double muiltper_freq = 0;

/* User Function ------------------------------------- */
uint8_t JudgeWave_Oneshot(float32_t *FFT_Out,uint32_t * freq_point,uint32_t * freq_ampl);
void Find_freq_ampl_mult(float32_t *Input,uint32_t * r_freq1);

void Judge_Digitalmodule_type(uint8_t * module_type);
void Judge_Analogmodule_type(uint8_t * module_type);

void Find_freq_ampl_Carrier(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq,uint16_t * maxmag_index);
void Find_freq_ampl_Module(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq,uint16_t * maxmag_index);

void AD9959_All_Init(void);

double Calculate_ma(uint16_t * AD_in,uint8_t * per);
uint8_t JudgeWave(float32_t *FFT_Out,uint32_t * freq_point,uint32_t * freq_ampl);
float KalmanFilter(float newdata);
double Mod_Signal_Ampl(float32_t *FFT_Out,uint16_t * carrier_ampl,uint16_t * carrier_index_extern,uint32_t *FreqDiff);
void TIM1_PWM_Init(uint16_t Center_freq);
uint32_t Calculate_Stable2(uint32_t freq1,uint32_t freq2);
double Vpp(uint16_t *In);
void bubbleSort(uint32_t * arr, uint8_t n);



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
	module_type_t module_type = cw; //调制类型
	theard_type_t theard_type = none; //线程类型
	//Ad9959下变频提供载波和调制信号
	AD9959_All_Init();
	//adc采集AM FM ASK FSK PSK信号做频谱分析
	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(adc_samplerate);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(adc_samplePoint,AD_modulate_signal);
	//采集有效值信号判别ASK FSK/PSK
	BSP_ADC2_GPIO_Init();
	BSP_ADC2_Init();
	BSP_ADC2_DMA_Init(adc_samplePoint,AD_lowfreq_signal);
	
	BSP_MULTI_ADC3_Init();
	//PWM给予LTC1068时钟滤波
	TIM1_PWM_Init(Calculate_Stable2(1000,0));
	
	// while(1)
	// {
	// 	// cfft_f32_mag(AD_modulate_signal,FFT_Out_modulate_signal); //调制信号FFT
	// 	for(uint16_t i = 0;i<5000;i++)
	// 	{
	// 		Serial_Printf(debug_uart,"%d\r,%d\r,%f\r\n",(uint16_t)(AD_modulate_signal[i]),i);//调试输出
	// 	}	
	// }
	

	while(1)
	{
		//delay_ms(500);
		if(Serial_GetRxFlag1() == 1)
		{
			if(APP_UART_Page(Serial_RxPacket1[0]) == 0x01)
			{
				unsigned char hexArray1[4]={Serial_RxPacket1[5],Serial_RxPacket1[4],Serial_RxPacket1[3],Serial_RxPacket1[2]};
				fpga_data = HexArrayToDecimal(hexArray1);

				if(module_type == fm && fm_flag == 1)
				{
					fm_flag = 0;
					delta_fmax = fpga_data / 2;
					
					mf = (double)delta_fmax / (double)Calculate_Stable2(freq_point[1],freq_point[0]);
					Serial_Printf(hmi_uart,"fmax.val=%d\xff\xff\xff",(uint32_t)(delta_fmax));//最大频偏fmax
					Serial_Printf(hmi_uart,"mf.val=%d\xff\xff\xff",(uint32_t)(mf*100));//调频度mf
					// continue;
					
				}
				if(module_type == fsk && fsk_flag == 1)
				{
					fsk_flag = 0;
					h = (double)fpga_data / (double)Calculate_Stable2(Rc,0);
					Serial_Printf(hmi_uart,"h.val=%d\xff\xff\xff",(uint16_t)(h*100));//移频键控系数 h
				// 	continue;
				}
			}
		}
		if(Serial_GetRxFlag3() == 1)
		{
			if(APP_UART_Page(Serial_RxPacket3[0]) == 0x01)//模拟调制
			{
				theard_type = anolog;
				continue;
			}
			else if(APP_UART_Page(Serial_RxPacket3[0]) == 0x02)//数字调制
			{
				theard_type = digital;
				continue;
			}
			else if(APP_UART_Page(Serial_RxPacket3[0]) == 0x03)//返回
			{
				theard_type = none;
				continue;
			}
		}
		if(theard_type == anolog)//模拟调制  CW AM FM
		{
			LED_Shine(100);

			cfft_f32_mag(AD_modulate_signal,FFT_Out_modulate_signal); //调制信号FFT
			
			freq_point_cnt = JudgeWave(FFT_Out_modulate_signal,freq_point,freq_ampl);//寻找有多少频点
			TIM1_PWM_Init(Calculate_Stable2(freq_point[1],freq_point[0]));//输出时钟
			ma = Mod_Signal_Ampl(FFT_Out_modulate_signal,&carrier_ampl,&carrier_index_extern,&FreqDiff);
			//判断模拟调制信号类型
			Judge_Analogmodule_type(&module_type);

		// 	for(uint16_t i = 0;i<2048;i++)
		// {
		// 	Serial_Printf(debug_uart,"%d\r,%d\r,%f\r\n",(uint16_t)(FFT_Out_modulate_signal[i]/1024),i,ma);
		// }

			if(module_type == cw)
			{
				Serial_Printf(hmi_uart,"type.txt=\"CW \"\xff\xff\xff");
				Serial_Printf(hmi_uart,"F.val=%d\xff\xff\xff",0);//调制信号频率F
				Serial_Printf(hmi_uart,"ma.val=%d\xff\xff\xff",0);//调幅度 ma
				Serial_Printf(hmi_uart,"mf.val=%d\xff\xff\xff",0);//调频度mf
				Serial_Printf(hmi_uart,"fmax.val=%d\xff\xff\xff",0);//最大频偏fmax
				continue;
			}
			else if(module_type == am)
			{
				Serial_Printf(hmi_uart,"mf.val=%d\xff\xff\xff",0);//调频度mf
				Serial_Printf(hmi_uart,"fmax.val=%d\xff\xff\xff",0);//最大频偏fmax
				Serial_Printf(hmi_uart,"type.txt=\"AM \"\xff\xff\xff");
				// if(freq_point[0] > freq_point[1])
				// {
				// 	F = freq_point[0] - freq_point[1];
				// }
				// else
				// {
				// 	F = freq_point[1] - freq_point[0];
				// }
				
				Serial_Printf(hmi_uart,"F.val=%d\xff\xff\xff",Calculate_Stable2(freq_point[1],freq_point[0]));//调制信号频率F
				// ma = (freq_ampl[11]+freq_ampl[10])*100/freq_ampl[12];
				Serial_Printf(hmi_uart,"ma.val=%d\xff\xff\xff",(uint32_t)(ma*100));//调幅度 ma
				continue;
			}
			else if(module_type == fm  && fm_flag == 0)
			{
				fm_flag = 1;
				Serial_Printf(hmi_uart,"ma.val=%d\xff\xff\xff",0);//调幅度 ma
				Serial_Printf(hmi_uart,"type.txt=\"FM \"\xff\xff\xff");
				// if(freq_point[0] > freq_point[1])
				// {
				// 	F = freq_point[0] - freq_point[1];
				// }
				// else
				// {
				// 	F = freq_point[1] - freq_point[0];
				// }
				// F = freq_point[0] - freq_point[1];
				Serial_Printf(hmi_uart,"F.val=%d\xff\xff\xff",Calculate_Stable2(freq_point[1],freq_point[0]));//调制信号频率F
				// Serial_Printf(hmi_uart,"mf.val=%d\xff\xff\xff",(uint32_t)(mf*100));//调频度mf
				Serial_Printf(hmi_uart,"fmax.val=%d\xff\xff\xff",(uint32_t)(delta_fmax));//最大频偏fmax
				continue;
			}
		}
		else if(theard_type == digital)//数字调制 ASK FSK PSK
		{
			LED_Shine(100);

			cfft_f32_mag(AD_modulate_signal,FFT_Out_modulate_signal); //调制信号FFT
			cfft_f32_mag(AD_lowfreq_signal,FFT_Out_lowfreq_signal); //低频信号FFT
			freq_point_cnt = JudgeWave(FFT_Out_modulate_signal,freq_point,freq_ampl);//寻找有多少频点
			//寻找调制信号的最大幅度和频率
			Find_freq_ampl_mult(FFT_Out_lowfreq_signal,&Rc); //寻找数字调制信号频点 码元速率
			TIM1_PWM_Init(Calculate_Stable2(Rc,0));//输出时钟
			

			// for(uint16_t i = 0;i<2048;i++)
			// {
			// 	Serial_Printf(debug_uart,"%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r\n",(uint16_t)(FFT_Out_modulate_signal[i]/2048),i,2*Rc,freq_point[0],freq_point[1],freq_point[2],freq_point[3],freq_point[4]);
			// }

			
			
			Judge_Digitalmodule_type(&module_type); //判断数字调制信号类型
			if(module_type == ask)
			{
				Serial_Printf(hmi_uart,"h.val=%d\xff\xff\xff",0);//移频键控系数 h
				Serial_Printf(hmi_uart,"typed.txt=\"ASK \"\xff\xff\xff");
				Serial_Printf(hmi_uart,"Rc.val=%d\xff\xff\xff",Calculate_Stable2(2*Rc,0));//码元速率 Rc
				continue;
			}
			else if(module_type == fsk)
			{
				fsk_flag = 1;
				Serial_Printf(hmi_uart,"typed.txt=\"FSK \"\xff\xff\xff");
				Serial_Printf(hmi_uart,"h.val=%d\xff\xff\xff",(uint16_t)(h));//移频键控系数 h
				Serial_Printf(hmi_uart,"Rc.val=%d\xff\xff\xff",Calculate_Stable2(2*Rc,0));//码元速率 Rc
				continue;
			}
			else if(module_type == psk)
			{

				Serial_Printf(hmi_uart,"Rc.val=%d\xff\xff\xff",Calculate_Stable2(freq_point[1],freq_point[0]));//码元速率 Rc
				Serial_Printf(hmi_uart,"h.val=%d\xff\xff\xff",0);//移频键控系数 h
				Serial_Printf(hmi_uart,"typed.txt=\"PSK \"\xff\xff\xff");
				continue;
			}
		}
		// bubbleSort(freq_point,13);
		// bubbleSort(freq_ampl,13);
		
	}

}
//			for(uint16_t i = 0;i<2048;i++)
//			{
//				Serial_Printf(USART3,"%d\r,%d\r,%d\r,%d\r\n",(uint16_t)(FFT_Out_Carrier[i]/4096),(uint16_t)(FFT_Out_Module[i]/4096),i,freq_point_cnt);
//			}

//9959初始化
void AD9959_All_Init(void)
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	//AD9959_Set_Fre(CH1, 9990000);//SD载波	//设置通道0频率100000Hz
	AD9959_Set_Fre(CH0, 1900000);//SD调制	//设置通道1频率100000Hz
	//AD9959_Set_Fre(CH2, 9990000);//SM载波	//设置通道2频率100000Hz
	//AD9959_Set_Fre(CH3, 9990000);//SM调制	//设置通道3频率100000Hz
		
	//AD9959_Set_Amp(CH1, 1023);//SD载波 			//设置通道0幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH0, 1023);//SD调制 			//设置通道1幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH2, 1023);//(uint32_t)(Input_Ampl*1023/536));//SM载波			//设置通道2幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH3, 1023);//(uint32_t)(Input_Ampl*1023/536));//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。));//SM调制 			//设置通道3幅度控制值1023，范围0~1023

	//AD9959_Set_Phase(CH1, 0);//SD载波			//设置通道0相位控制值0(0度)，范围0~16383
	AD9959_Set_Phase(CH0, 0);//SD调制			//设置通道1相位控制值4096(90度)，范围0~16383
	//AD9959_Set_Phase(CH2, 0);//SM载波			//设置通道2相位控制值8192(180度)，范围0~16383.
	//AD9959_Set_Phase(CH3, 0);//SM调制	//设置通道3相位控制值12288(270度)，范围0~16383
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
}
//测量AM调制度 
double Mod_Signal_Ampl(float32_t *FFT_Out,uint16_t * carrier_ampl,uint16_t * carrier_index_extern,uint32_t *FreqDiff)
{
	float32_t Input[MAX_FFT_N];
	double Carrier = 0,ModSignal1 = 0,ModSignal2 = 0;
	uint16_t carrier_index = 0,modsignal1_index = 0;
	for(uint16_t i = 0;i<4096;i++)
	{
		Input[i] = FFT_Out[i];
	}
	for(uint16_t i = 5;i<4096/2;i++)
	{
		if(Input[i]/1024 > Carrier)
		{
			Carrier = Input[i]/1024;//Max_Carrier_ampl
			*carrier_ampl = Input[i]/1024;
			carrier_index = i;
			*carrier_index_extern = i;
		}
	}
	for(uint16_t i = carrier_index - 5 ;i<carrier_index + 5;i++)
	{
		Input[i] = 0;
	}
	//Input[carrier_index] = 0;
	for(uint16_t i = 5;i<4096/2;i++)
	{
		if(Input[i]/1024 > ModSignal1)
		{
			ModSignal1 = Input[i]/1024;//Max_Carrier_ampl
			modsignal1_index = i;
		}
	}
	//频点下标差
	if(carrier_index>modsignal1_index)
	{
		*FreqDiff = (carrier_index-modsignal1_index)*122.0703125;
	}else{
		*FreqDiff = (modsignal1_index-carrier_index)*122.0703125;
	}
	
	for(uint16_t i = modsignal1_index - 5 ;i<modsignal1_index + 5;i++)
	{
		Input[i] = 0;
	}
	//Input[modsignal1_index] = 0;
	for(uint16_t i = 5;i<4096/2;i++)
	{
		if(Input[i]/1024 > ModSignal2)
		{
			ModSignal2 = Input[i]/1024;//Max_Carrier_ampl
		}
	}
	
	return ((ModSignal2+ModSignal1))*100/Carrier;
}
//判断调制类型 
uint8_t JudgeWave(float32_t *FFT_Out,uint32_t * freq_point,uint32_t * freq_ampl)
{
	//CW->0     AM->1      FM->2
	uint16_t fft_point = 4096;
	uint8_t r_FreqType = 0;
	float32_t Input[MAX_FFT_N];
	double max = 0;
	double t_ampl,t_freq;//临时变量存储幅度 频率
	double fft_freq_step = 500000.0/fft_point;//fft频率分辨率
	uint16_t ref_dbV = 60;//基准幅度 小于频率清零
	uint16_t freq_point_index = 0;
	uint8_t freq_point_cnt = 0;
	//uint8_t freq_point[13];
	
	//不改变输出频谱图
	for(uint16_t i = 0;i<fft_point;i++)
	{
		Input[i] = FFT_Out[i]/1024;
	}
//	for(uint16_t i = 5;i<2048;i++)
//	{
//		if(Input[i] > t_ampl)
//		{
//			t_ampl = Input[i];//Max_ampl
//		}
//	}
//	ref_dbV = t_ampl/10;
	//寻找13个频点
	for(uint16_t k = 0;k<13;k++)
	{
		t_ampl = 0;
		freq_point_index = 0;//初始清零
		for(uint16_t i = 5;i<fft_point/2;i++)
		{
			if(Input[i] > t_ampl)
			{
				t_ampl = Input[i];//Max_ampl
				freq_ampl[k] = (uint32_t)t_ampl*3.55871;
				freq_point_index = i;
				freq_point[k] = (uint32_t)(fft_freq_step*freq_point_index);
			}
		}
		freq_point_cnt += 1;
		if(t_ampl < ref_dbV)
		{
			freq_point[k] = 0;
			freq_ampl[k] = 0;
			freq_point_cnt -= 1;
		}
		for(uint16_t i = freq_point_index - 5;i<freq_point_index+5;i++)
		{
			Input[i] = 0;
		}
	}
	r_FreqType = freq_point_cnt;
	
	return r_FreqType;
}
/*
// void Find_freq_ampl_mult(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq1,uint32_t * r_freq2,uint32_t * r_freq3,uint32_t * r_freq4,uint32_t * r_freq5)
// {
// 	float32_t Data[MAX_FFT_N];
// 	double t_ampl,t_freq;
// 	double freqpoint_index;
// 	uint32_t meanfreq_point[5];
// 	//freq1-------------------------------
// 	for(uint16_t i = 10;i<4096/2;i++)
// 	{
// 		if(Data[i]/4096 > t_ampl)
// 		{
// 			t_ampl = Data[i]/4096;//Max_ampl
// 			*r_ampl = t_ampl*3.55871;
// 			freqpoint_index = i;
// 			*r_freq1 = (uint32_t)(48.828125*freqpoint_index);
// 		}
// 	}
// 	if(t_ampl < 10)
// 	{
// 		*r_freq1 = 0;
// 	}
// 	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
// 	{
// 		Data[i] = 0;
// 	}
// 	//freq2-------------------------------
// 	t_ampl = 0;
// 	freqpoint_index = 0;
// 	for(uint16_t i = 10;i<4096/2;i++)
// 	{
// 		if(Data[i]/4096 > t_ampl)
// 		{
// 			t_ampl = Data[i]/4096;//Max_ampl
// 			*r_ampl = t_ampl*3.55871;
// 			freqpoint_index = i;
// 			*r_freq2 = (uint32_t)(48.828125*freqpoint_index);
// 		}
// 	}
// 	if(t_ampl < 10)
// 	{
// 		*r_freq2 = 0;
// 	}
// 	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
// 	{
// 		Data[i] = 0;
// 	}
	
// 	//freq3-------------------------------
// 	t_ampl = 0;
// 	freqpoint_index = 0;
// 	for(uint16_t i = 10;i<4096/2;i++)
// 	{
// 		if(Data[i]/4096 > t_ampl)
// 		{
// 			t_ampl = Data[i]/4096;//Max_ampl
// 			*r_ampl = t_ampl*3.55871;
// 			freqpoint_index = i;
// 			*r_freq3 = (uint32_t)(48.828125*freqpoint_index);
// 		}
// 	}
// 	if(t_ampl < 10)
// 	{
// 		*r_freq3 = 0;
// 	}
// 	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
// 	{
// 		Data[i] = 0;
// 	}
	
// 	//freq4-------------------------------
// 	t_ampl = 0;
// 	freqpoint_index = 0;
// 	for(uint16_t i = 10;i<4096/2;i++)
// 	{
// 		if(Data[i]/4096 > t_ampl)
// 		{
// 			t_ampl = Data[i]/4096;//Max_ampl
// 			*r_ampl = t_ampl*3.55871;
// 			freqpoint_index = i;
// 			*r_freq4 = (uint32_t)(48.828125*freqpoint_index);
// 		}
// 	}
// 	if(t_ampl < 10)
// 	{
// 		*r_freq4 = 0;
// 	}
// 	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
// 	{
// 		Data[i] = 0;
// 	}
	
// 	//freq5-------------------------------
// 	t_ampl = 0;
// 	freqpoint_index = 0;
// 	for(uint16_t i = 10;i<4096/2;i++)
// 	{
// 		if(Data[i]/4096 > t_ampl)
// 		{
// 			t_ampl = Data[i]/4096;//Max_ampl
// 			*r_ampl = t_ampl*3.55871;
// 			freqpoint_index = i;
// 			*r_freq5 = (uint32_t)(48.828125*freqpoint_index);
// 		}
// 	}
// 	if(t_ampl < 10)
// 	{
// 		*r_freq5 = 0;
// 	}
// 	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
// 	{
// 		Data[i] = 0;
// 	}
	
// 	//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(int)(t_ampl*355.871));
// }
*/

uint8_t JudgeWave_Oneshot(float32_t *FFT_Out,uint32_t * freq_point,uint32_t * freq_ampl)
{
	uint8_t r_FreqType = 0;
	float32_t Input[MAX_FFT_N];
	double max = 0;
	double t_ampl,t_freq;//临时变量存储幅度 频率
	double fft_freq_step = 15.2587890625;//fft频率分辨率
	uint16_t ref_dbV = 60;//基准幅度 小于频率清零
	uint16_t freq_point_index = 0;
	uint8_t freq_point_cnt = 0;
	//uint8_t freq_point[13];
	
	//不改变输出频谱图
	for(uint16_t i = 0;i<32768;i++)
	{
		Input[i] = FFT_Out[i]/4096;
	}

	//寻找13个频点
	
	
	for(uint16_t i = 20,k = 0;i<16384;i++)
	{	//前后取峰值
		t_ampl = 0;
		freq_point_index = 0;//初始清零
		if(Input[i] > t_ampl && Input[i] > Input[i-1] && Input[i] > Input[i+1])
		{
			t_ampl = Input[i];//Max_ampl
			freq_ampl[k] = (uint32_t)t_ampl*3.55871;
			freq_point_index = i;
			freq_point[k] = (uint32_t)(fft_freq_step*freq_point_index);
			k += 1; //频点下标
			if(k >= 13)
			{
				break; //最多取13个频点
			}	
		}
	}
	for(uint16_t i = 0;i<13;i++)
	{
		if(freq_ampl[i] < ref_dbV)
		{
			freq_point[i] = 0;
			freq_ampl[i] = 0;
			freq_point_cnt -= 1;
		}
		else
		{
			freq_point_cnt += 1;
		}
	}
	r_FreqType = freq_point_cnt;
	
	return r_FreqType;
}
//计算低频率
void Find_freq_ampl_mult(float32_t *Input,uint32_t * r_freq1)
{
	double t_ampl,t_freq;
	double freqpoint_index;
	//freq1-------------------------------
	for(uint16_t i = 5;i<4096/2;i++)
	{
		if(Input[i]/2048 > t_ampl)
		{
			t_ampl = Input[i]/2048;//Max_ampl
			// *r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq1 = (uint32_t)(122.0703125*freqpoint_index);
		}
	}
}

uint32_t Calculate_Stable2(uint32_t freq1,uint32_t freq2)
{
	uint32_t muiltper_freq_i;
	uint32_t r_freq;
	
	if(freq2 > freq1)
	{
		muiltper_freq_i = freq2 - freq1;
	}
	else{
		muiltper_freq_i = freq1 - freq2;
	}
	//muiltper_freq_i = (uint32_t)((double)muiltper_freq*64000)/100000*100000;
	// if(muiltper_freq < 0)
	// {
	// 	muiltper_freq_i = -muiltper_freq;
	// }
	// else if(muiltper_freq >=0)
	// {
	// 	muiltper_freq_i = muiltper_freq;
	// }
	
	
	if(muiltper_freq_i > 500 - 200 && muiltper_freq_i < 500 + 200)
	{
		r_freq = 500;
	}
	else if(muiltper_freq_i > 1000 - 200 && muiltper_freq_i < 1000 + 200)
	{
		r_freq = 1000;
	}
	else if(muiltper_freq_i > 1500 - 200 && muiltper_freq_i < 1500 + 200)
	{
		r_freq = 1500;
	}
	else if(muiltper_freq_i > 2000 - 200 && muiltper_freq_i < 2000 + 200)
	{
		r_freq = 2000;
	}
	else if(muiltper_freq_i > 2500 - 200 && muiltper_freq_i < 2500 + 200)
	{
		r_freq = 2500;
	}
	else if(muiltper_freq_i > 3000 - 200 && muiltper_freq_i < 3000 + 200)
	{
		r_freq = 3000;
	}
	else if(muiltper_freq_i > 3500 - 200 && muiltper_freq_i < 3500 + 200)
	{
		r_freq = 3500;
	}
	else if(muiltper_freq_i > 4000 - 200 && muiltper_freq_i < 4000 + 200)
	{
		r_freq = 4000;
	}
	else if(muiltper_freq_i > 4500 - 200 && muiltper_freq_i < 4500 + 200)
	{
		r_freq = 4500;
	}
	else if(muiltper_freq_i > 5000 - 200 && muiltper_freq_i < 5000 + 200)
	{
		r_freq = 5000;
	}
	else if(muiltper_freq_i > 5500 - 200 && muiltper_freq_i < 5500 + 200)
	{
		r_freq = 5500;
	}
	else if(muiltper_freq_i > 6000 - 200 && muiltper_freq_i < 6000 + 200)
	{
		r_freq = 6000;
	}
	else if(muiltper_freq_i > 6500 - 200 && muiltper_freq_i < 6500 + 200)
	{
		r_freq = 6500;
	}
	else if(muiltper_freq_i > 7000 - 200 && muiltper_freq_i < 7000 + 200)
	{
		r_freq = 7000;
	}
	else if(muiltper_freq_i > 7500 - 200 && muiltper_freq_i < 7500 + 200)
	{
		r_freq = 7500;
	}
	else if(muiltper_freq_i > 8000 - 200 && muiltper_freq_i < 8000 + 200)
	{
		r_freq = 8000;
	}
	else if(muiltper_freq_i > 8500 - 200 && muiltper_freq_i < 8500 + 200)
	{
		r_freq = 8500;
	}
	else if(muiltper_freq_i > 9000 - 200 && muiltper_freq_i < 9000 + 200)
	{
		r_freq = 9000;
	}
	else if(muiltper_freq_i > 9500 - 200 && muiltper_freq_i < 9500 + 200)
	{
		r_freq = 9500;
	}
	else if(muiltper_freq_i > 10000 - 200 && muiltper_freq_i < 10000 + 200)
	{
		r_freq = 10000;
	}
	else if(muiltper_freq_i > 10500 - 200 && muiltper_freq_i < 10500 + 200)
	{
		r_freq = 10500;
	}
	return  r_freq;
}


void TIM1_PWM_Init(uint16_t Center_freq)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);  	//TIM1时钟使能    
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); 	//使能PORTA时钟	
	//复用不能写成下面,会出问题
	//GPIO_PinAFConfig(GPIOA,GPIO_PinSource8|GPIO_PinSource11,GPIO_AF_TIM1); //GPIO复用为定时器1
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource8, GPIO_AF_TIM1); //复用GPIOA_Pin8为TIM1_Ch1, 
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource11, GPIO_AF_TIM1);//复用GPIOA_Pin11为TIM1_Ch4,注意没有CH4N 
	//分开写
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_11;           //GPIO
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        //复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;      //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;        //上拉
	GPIO_Init(GPIOA,&GPIO_InitStructure);              //初始化P
	
	TIM_TimeBaseStructure.TIM_Prescaler=0x0;  //定时器分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period= (1680000 / Center_freq) - 1;   //自动重装载值
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	//TIM_TimeBaseStructure.TIM_RepetitionCounter = 0x0;//默认就为0
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseStructure);//初始化定时器1
	//初始化TIM1  PWM模式	
	//PWM 模式 1–– 在递增计数模式下，只要 TIMx_CNT<TIMx_CCR1，通道 1 便为有效状态，否则为无效状态。在递减计数模式下，
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //PWM1为正常占空比模式，PWM2为反极性模式
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low; //输出极性:TIM输出比较极性低,有效电平为低电平
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
	//在空闲时输出     低,这里的设置可以改变TIM_OCPolarity 如果没这句，第1通道有问题

	TIM_OCInitStructure.TIM_Pulse = (840000 / Center_freq); //输入通道1 CCR1（占空比数值）
	TIM_OC1Init(TIM1, &TIM_OCInitStructure); //Ch1初始化 

	TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);  //使能TIM1在CCR1上的预装载寄存器,CCR自动装载默认也是打开的
	TIM_ARRPreloadConfig(TIM1,ENABLE);//ARPE使能 
	TIM_Cmd(TIM1, ENABLE);  //使能TIM1
	TIM_CtrlPWMOutputs(TIM1, ENABLE);//使能TIM1的PWM输出，TIM1与TIM8有效,如果没有这行会问题
}

void bubbleSort(uint32_t * arr, uint8_t n)
{
	int i, j, temp;
	for (i = 0; i < n-1; i++)
	{
		for (j = 0; j < n-i-1; j++)
		{
			if (arr[j] > arr[j+1]) 
			{
				// 交换元素
				temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}

void Judge_Analogmodule_type(uint8_t * module_type)
{
	if(freq_point_cnt == 1)
	{
		*module_type = cw; //调制类型为CW
	}
	else if(freq_point_cnt == 3)
	{
		*module_type = am; //调制类型为AM
	}
	else if(freq_point_cnt > 3)
	{
		*module_type = fm; //调制类型为FM
	}
	else{
		//*module_type = pm; //调制类型为PM*module_type = cw; //调制类型为CW
	}
}

void Judge_Digitalmodule_type(uint8_t * module_type)
{
	//			ASK                          FSK
	//			|                            |
	//      |	|	|				   |     |     |
	//  |   |	|	|	|              |  |	 |	|  |
	// uint32_t t_0_1_diff = 0,t_0_3_diff = 0;
	// uint32_t diff1, diff2, diff3, diff4, diff_avg = 0;

	// if(freq_point[0] > freq_point[1])
	// {
	// 	t_0_1_diff = freq_point[0] - freq_point[1];
	// }
	// else
	// {
	// 	t_0_1_diff = freq_point[1] - freq_point[0];
	// }
	// if(freq_point[0] > freq_point[3])
	// {
	// 	t_0_3_diff = freq_point[0] - freq_point[3];
	// }
	// else
	// {
	// 	t_0_3_diff = freq_point[3] - freq_point[0];
	// }

	// bubbleSort(freq_point,5);
	// diff1 = freq_point[1] - freq_point[0];
	// diff2 = freq_point[2] - freq_point[1];
	// diff3 = freq_point[3] - freq_point[2];
	// diff4 = freq_point[4] - freq_point[3];
	// diff_avg = (diff1 + diff2 + diff3 + diff4) / 4;

	uint16_t rms_af = 0;

	rms_af = Get_AD3(ADC_Channel_11)*3300/4095;

	// if(Calculate_Stable2(freq_point[1] - freq_point[0]) == 2*Calculate_Stable2(Rc))
	// {
	// 	*module_type = psk; //调制类型为PSK
	// }
	if(rms_af < 300)
	{
		*module_type = ask; //调制类型为ASK
		//continue;
	}
	else if(rms_af > 300)
	{
		if(Calculate_Stable2(freq_point[1] , freq_point[0]) == 2*Calculate_Stable2(Rc,0) || Calculate_Stable2(freq_point[1] , freq_point[0]) > 10000)
		{
			*module_type = psk; //调制类型为PSK
			//continue;
		}
		else
		{
			*module_type = fsk; //调制类型为FSK
			//continue;
		}
		
	}
	else
	{
		*module_type = none; //调制类型为无
	}
}