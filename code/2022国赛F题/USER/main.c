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

uint16_t AD_Carrier[10000];
uint16_t AD_Module[10000];
float32_t FFT_Out_Carrier[MAX_FFT_N];
float32_t FFT_Out_Module[MAX_FFT_N];

double Signal_Ampl = 0;
uint8_t FreqPoint_Num = 0;
uint16_t carrier_index_extern = 0;
double FreqDiff = 0;

uint16_t carrier_ampl = 0;
uint32_t carrier_freq = 100;
uint16_t carrier_index = 0;

uint16_t module_ampl = 0;
uint32_t module_freq = 1000;
uint16_t module_index = 0;

uint8_t thread_flag = 0;
double g_vpp = 0 ;

double ma = 0; 

uint8_t freq_point_cnt;
uint16_t fm_modulefreq = 0;
uint32_t freq_point[13];
uint32_t freq_ampl[13];

uint32_t delta_fm;

/* User Extern --------------------------------------- */
extern uint16_t Fre;

extern uint32_t TIM7_LastCnt;
extern uint32_t TIM_ExtCntFreq;
double muiltper_freq = 0;

/* User Function ------------------------------------- */
void Find_freq_ampl_Carrier(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq,uint16_t * maxmag_index);
void Find_freq_ampl_Module(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq,uint16_t * maxmag_index);
void AD9959_All_Init(void);
double Calculate_ma(uint16_t * AD_in,uint8_t * per);
uint8_t JudgeWave(float32_t *FFT_Out,uint32_t * freq_point,uint32_t * freq_ampl);
float KalmanFilter(float newdata);
double Mod_Signal_Ampl(float32_t *FFT_Out,uint16_t * carrier_ampl,uint16_t * carrier_index_extern,uint32_t *FreqDiff);
void TIM1_PWM_Init(uint16_t Center_freq);
void Find_freq_ampl_mult(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq1,uint32_t * r_freq2,uint32_t * r_freq3,uint32_t * r_freq4,uint32_t * r_freq5);
uint32_t Calculate_Stable(uint32_t muiltper_freq);
uint32_t Calculate_Stable2(uint32_t muiltper_freq);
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
	
	BSP_ADC1_GPIO_Init();
	BSP_ADC_TIM2_Init(500000);
	BSP_ADC1_Init();
	BSP_ADC1_DMA_Init(10000,AD_Carrier);
	
	BSP_ADC2_GPIO_Init();
	BSP_ADC2_Init();
	BSP_ADC2_DMA_Init(10000,AD_Module);
	
	AD9959_All_Init();
	
	TIM1_PWM_Init(Calculate_Stable2(1000));
	
	thread_flag = 1;
	
	while(1)
	{
//		if(thread_flag == 1)
//		{
			//寻找载波频率
			cfft_f32_mag(AD_Carrier,FFT_Out_Carrier); //载波FFT
			Find_freq_ampl_Carrier(FFT_Out_Carrier,&carrier_ampl,&carrier_freq,&carrier_index); //寻找载波频率
			Serial_Printf(USART1,"n2.val=%d\xff\xff\xff",(uint32_t)Calculate_Stable(carrier_freq)); //显示载波频率
			
			AD9959_Set_Fre(CH2, (uint32_t)(Calculate_Stable(carrier_freq) - 100000));//SD调制	//设置通道1频率100000Hz//Find_freq_ampl_mult(FFT_Out,&target_ampl,&freq_arr[0],&freq_arr[1],&freq_arr[2],&freq_arr[3],&freq_arr[4]);
			IO_Update();
			
//			thread_flag = 2;
////		}
//		if(thread_flag == 2)
//		{
			//寻找调制频率
			cfft_f32_mag(AD_Module,FFT_Out_Module);  //解调信号fft
			
			//Find_freq_ampl_Module(FFT_Out_Module,&module_ampl,&module_freq,&module_index);
			
			//Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",(uint32_t)Calculate_Stable2(module_freq));
			
			//TIM1_PWM_Init(Calculate_Stable2(module_freq));//给LTC1068时钟滤波
			//ma = Mod_Signal_Ampl(FFT_Out_Module, &module_ampl,&module_index,&module_freq);
			freq_point_cnt = JudgeWave(FFT_Out_Module,freq_point,freq_ampl);//寻找有多少频点
			
			//Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",(uint32_t)Calculate_Stable2(delta_fm));
			//TIM1_PWM_Init(Calculate_Stable2(delta_fm));//给LTC1068时钟滤波
			
			bubbleSort(freq_point,13);
			bubbleSort(freq_ampl,13);
			
			delta_fm = freq_point[12] - freq_point[11];
			ma = (freq_ampl[11]+freq_ampl[10])*100/freq_ampl[12];
			
			//Find_freq_ampl_Module(FFT_Out_Module,&module_ampl,&module_freq,&module_index);
			Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",(uint32_t)Calculate_Stable2(delta_fm));
			//IM1_PWM_Init(Calculate_Stable2(delta_fm));
			
			
			if(freq_point_cnt < 3)
			{
				Serial_Printf(USART1,"t4.txt=\"连续波信号 \"\xff\xff\xff");
				Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",0);
				Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(uint16_t)0);//调幅度
				Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",(uint16_t)0);//调频度
				Serial_Printf(USART1,"n1.val=%d\xff\xff\xff",(uint16_t)0);//最大频偏
				thread_flag = 3;
			}
			else if(freq_point_cnt >= 3 && freq_point_cnt <= 4)
			{
				Serial_Printf(USART1,"t4.txt=\"AM调制信号 \"\xff\xff\xff");
				Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",(uint16_t)0);//调频度
				Serial_Printf(USART1,"n1.val=%d\xff\xff\xff",(uint16_t)0);//最大频偏
				thread_flag = 4;
			}
			else if(freq_point_cnt > 4)
			{
				//Serial_Printf(USART1,"n0.val=%d\xff\xff\xff",(uint32_t)Calculate_Stable2(delta_fm));
				Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(uint16_t)0);
				Serial_Printf(USART1,"t4.txt=\"FM调制信号 \"\xff\xff\xff");
				thread_flag = 5;
			}
//			for(uint16_t i = 0;i<2048;i++)
//			{
//				Serial_Printf(USART3,"%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r,%d\r\n",(uint16_t)(FFT_Out_Carrier[i]/4096),(uint16_t)(FFT_Out_Module[i]/4096),i,delta_fm,freq_point[1],freq_point[2],freq_point[3],freq_point[4],freq_point[5],freq_point[6],freq_point[7],freq_point[8],freq_point[9],freq_point[10],freq_point[11],freq_point[12],freq_point_cnt);
//			}
//		}
		if(thread_flag == 3)
		{
			thread_flag = 1;
		}
		else if(thread_flag == 4)
		{
			Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(uint16_t)(ma*100));
			thread_flag = 1;
		}
		else if(thread_flag == 5)
		{
			uint32_t max_fm,min_fm = 10000000;
			bubbleSort(freq_point,13);
			//freq_point
			for(uint16_t i = 0;i<13;i++)
			{
				if(freq_point[i] > max_fm && freq_point[i] != 0)
				{
					max_fm = freq_point[i];
				}
				if(freq_point[i] < min_fm && freq_point[i] != 0)
				{
					min_fm = freq_point[i];
				}
			}
			Serial_Printf(USART1,"x1.val=%d\xff\xff\xff",(uint16_t)((max_fm-min_fm)*50/Calculate_Stable2(delta_fm))-100);//调频度
			Serial_Printf(USART1,"n1.val=%d\xff\xff\xff",(uint32_t)((((max_fm-min_fm)*50/Calculate_Stable2(delta_fm))-100)*Calculate_Stable2(delta_fm)/100));//最大频偏    (max_fm-min_fm)/2
			thread_flag = 1;
		}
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
	AD9959_Set_Fre(CH2, 9990000);//SD调制	//设置通道1频率100000Hz
	//AD9959_Set_Fre(CH2, 9990000);//SM载波	//设置通道2频率100000Hz
	//AD9959_Set_Fre(CH3, 9990000);//SM调制	//设置通道3频率100000Hz
		
	//AD9959_Set_Amp(CH1, 1023);//SD载波 			//设置通道0幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH2, 1023);//SD调制 			//设置通道1幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH2, 1023);//(uint32_t)(Input_Ampl*1023/536));//SM载波			//设置通道2幅度控制值1023，范围0~1023
	//AD9959_Set_Amp(CH3, 1023);//(uint32_t)(Input_Ampl*1023/536));//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。));//SM调制 			//设置通道3幅度控制值1023，范围0~1023

	//AD9959_Set_Phase(CH1, 0);//SD载波			//设置通道0相位控制值0(0度)，范围0~16383
	AD9959_Set_Phase(CH2, 0);//SD调制			//设置通道1相位控制值4096(90度)，范围0~16383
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
		if(Input[i]/4096 > Carrier)
		{
			Carrier = Input[i]/4096;//Max_Carrier_ampl
			*carrier_ampl = Input[i]/4096;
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
		if(Input[i]/4096 > ModSignal1)
		{
			ModSignal1 = Input[i]/4096;//Max_Carrier_ampl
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
		if(Input[i]/4096 > ModSignal2)
		{
			ModSignal2 = Input[i]/4096;//Max_Carrier_ampl
		}
	}
	
	return ((ModSignal2+ModSignal1))*100/Carrier;
}
//判断调制类型 
uint8_t JudgeWave(float32_t *FFT_Out,uint32_t * freq_point,uint32_t * freq_ampl)
{
	//CW->0     AM->1      FM->2
	uint8_t r_FreqType = 0;
	float32_t Input[MAX_FFT_N];
	double max = 0;
	double t_ampl,t_freq;//临时变量存储幅度 频率
	double fft_freq_step = 122.0703125;//fft频率分辨率
	uint16_t ref_dbV = 10;//基准幅度 小于频率清零
	uint16_t freq_point_index = 0;
	uint8_t freq_point_cnt = 0;
	//uint8_t freq_point[13];
	
	//不改变输出频谱图
	for(uint16_t i = 0;i<4096;i++)
	{
		Input[i] = FFT_Out[i]/4096;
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
		for(uint16_t i = 5;i<2048;i++)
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

void Find_freq_ampl_mult(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq1,uint32_t * r_freq2,uint32_t * r_freq3,uint32_t * r_freq4,uint32_t * r_freq5)
{
	float32_t Data[MAX_FFT_N];
	double t_ampl,t_freq;
	double freqpoint_index;
	uint32_t meanfreq_point[5];
	//freq1-------------------------------
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq1 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	if(t_ampl < 10)
	{
		*r_freq1 = 0;
	}
	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
	{
		Data[i] = 0;
	}
	//freq2-------------------------------
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq2 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	if(t_ampl < 10)
	{
		*r_freq2 = 0;
	}
	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
	{
		Data[i] = 0;
	}
	
	//freq3-------------------------------
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq3 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	if(t_ampl < 10)
	{
		*r_freq3 = 0;
	}
	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
	{
		Data[i] = 0;
	}
	
	//freq4-------------------------------
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq4 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	if(t_ampl < 10)
	{
		*r_freq4 = 0;
	}
	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
	{
		Data[i] = 0;
	}
	
	//freq5-------------------------------
	t_ampl = 0;
	freqpoint_index = 0;
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Data[i]/4096 > t_ampl)
		{
			t_ampl = Data[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*r_freq5 = (uint32_t)(48.828125*freqpoint_index);
		}
	}
	if(t_ampl < 10)
	{
		*r_freq5 = 0;
	}
	for(uint16_t i = freqpoint_index - 15;i<freqpoint_index+15;i++)
	{
		Data[i] = 0;
	}
	
	//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(int)(t_ampl*355.871));
}




void Find_freq_ampl_Carrier(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq,uint16_t * maxmag_index)
{
	float32_t Data[MAX_FFT_N];
	double t_ampl,t_freq;
	double freqpoint_index;
	for(uint16_t i = 0;i<4096;i++)
	{
		Data[i] = Input[i];
	}
	for(uint16_t i = 10;i<4096/2;i++)
	{
		if(Input[i]/4096 > t_ampl)
		{
			t_ampl = Input[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*maxmag_index = i;
			*r_freq = (uint32_t)(122.0703125*freqpoint_index);
		}
	}
	//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(int)(t_ampl*355.871));
}

void Find_freq_ampl_Module(float32_t *Input,uint16_t * r_ampl,uint32_t * r_freq,uint16_t * maxmag_index)
{
	float32_t Data[MAX_FFT_N];
	double t_ampl,t_freq;
	double freqpoint_index;
	for(uint16_t i = 0;i<4096;i++)
	{
		Data[i] = Input[i];
	}
	for(uint16_t i = 5;i<4096/2;i++)
	{
		if(Input[i]/4096 > t_ampl)
		{
			t_ampl = Input[i]/4096;//Max_ampl
			*r_ampl = t_ampl*3.55871;
			freqpoint_index = i;
			*maxmag_index = i;
			*r_freq = (uint32_t)(122.0703125*freqpoint_index);
		}
	}
	//Serial_Printf(USART1,"x0.val=%d\xff\xff\xff",(int)(t_ampl*355.871));
}







uint32_t Calculate_Stable(uint32_t muiltper_freq)
{
	uint32_t muiltper_freq_i;
	uint32_t r_freq;
	
	//muiltper_freq_i = (uint32_t)((double)muiltper_freq*64000)/100000*100000;
	muiltper_freq_i = muiltper_freq*256;
	
	if(muiltper_freq_i > 9000000 - 250000 && muiltper_freq_i < 9000000 + 250000)
	{
		r_freq = 9000000;
	}
	else if(muiltper_freq_i > 9500000 - 250000 && muiltper_freq_i < 9500000 + 250000)
	{
		r_freq = 9500000;
	}
	else if(muiltper_freq_i > 10000000 - 250000 && muiltper_freq_i < 10000000 + 250000)
	{
		r_freq = 10000000;
	}
	else if(muiltper_freq_i > 10500000 - 250000 && muiltper_freq_i < 10500000 + 250000)
	{
		r_freq = 10500000;
	}
	else if(muiltper_freq_i > 11000000 - 250000 && muiltper_freq_i < 11000000 + 250000)
	{
		r_freq = 11000000;
	}
	else if(muiltper_freq_i > 11500000 - 250000 && muiltper_freq_i < 11500000 + 250000)
	{
		r_freq = 11500000;
	}
	else if(muiltper_freq_i > 12000000 - 250000 && muiltper_freq_i < 12000000 + 250000)
	{
		r_freq = 12000000;
	}
	else if(muiltper_freq_i > 12500000 - 250000 && muiltper_freq_i < 12500000 + 250000)
	{
		r_freq = 12500000;
	}
	else if(muiltper_freq_i > 13000000 - 250000 && muiltper_freq_i < 13000000 + 250000)
	{
		r_freq = 13000000;
	}
	else if(muiltper_freq_i > 13500000 - 250000 && muiltper_freq_i < 13500000 + 250000)
	{
		r_freq = 13500000;
	}
	else if(muiltper_freq_i > 14000000 - 250000 && muiltper_freq_i < 14000000 + 250000)
	{
		r_freq = 14000000;
	}
	else if(muiltper_freq_i > 14500000 - 250000 && muiltper_freq_i < 14500000 + 250000)
	{
		r_freq = 14500000;
	}
	else if(muiltper_freq_i > 15000000 - 250000 && muiltper_freq_i < 15000000 + 250000)
	{
		r_freq = 15000000;
	}
	else if(muiltper_freq_i > 15500000 - 250000 && muiltper_freq_i < 15500000 + 250000)
	{
		r_freq = 15500000;
	}
	else if(muiltper_freq_i > 16000000 - 250000 && muiltper_freq_i < 16000000 + 250000)
	{
		r_freq = 16000000;
	}
	else if(muiltper_freq_i > 16500000 - 250000 && muiltper_freq_i < 16500000 + 250000)
	{
		r_freq = 16500000;
	}
	else if(muiltper_freq_i > 17000000 - 250000 && muiltper_freq_i < 17000000 + 250000)
	{
		r_freq = 17000000;
	}
	else if(muiltper_freq_i > 17500000 - 250000 && muiltper_freq_i < 17500000 + 250000)
	{
		r_freq = 17500000;
	}
	else if(muiltper_freq_i > 18000000 - 250000 && muiltper_freq_i < 18000000 + 250000)
	{
		r_freq = 18000000;
	}
	else if(muiltper_freq_i > 18500000 - 250000 && muiltper_freq_i < 18500000 + 250000)
	{
		r_freq = 18500000;
	}
	else if(muiltper_freq_i > 19000000 - 250000 && muiltper_freq_i < 19000000 + 250000)
	{
		r_freq = 19000000;
	}
	else if(muiltper_freq_i > 19500000 - 250000 && muiltper_freq_i < 19500000 + 250000)
	{
		r_freq = 19500000;
	}
	else if(muiltper_freq_i > 20000000 - 250000 && muiltper_freq_i < 20000000 + 250000)
	{
		r_freq = 20000000;
	}
	else if(muiltper_freq_i > 20500000 - 250000 && muiltper_freq_i < 20500000 + 250000)
	{
		r_freq = 20500000;
	}
	else if(muiltper_freq_i > 21000000 - 250000 && muiltper_freq_i < 21000000 + 250000)
	{
		r_freq = 21000000;
	}
	else if(muiltper_freq_i > 21500000 - 250000 && muiltper_freq_i < 21500000 + 250000)
	{
		r_freq = 21500000;
	}
	else if(muiltper_freq_i > 22000000 - 250000 && muiltper_freq_i < 22000000 + 250000)
	{
		r_freq = 22000000;
	}
	else if(muiltper_freq_i > 22500000 - 250000 && muiltper_freq_i < 22500000 + 250000)
	{
		r_freq = 22500000;
	}
	else if(muiltper_freq_i > 23000000 - 250000 && muiltper_freq_i < 23000000 + 250000)
	{
		r_freq = 23000000;
	}
	else if(muiltper_freq_i > 23500000 - 250000 && muiltper_freq_i < 23500000 + 250000)
	{
		r_freq = 23500000;
	}
	else if(muiltper_freq_i > 24000000 - 250000 && muiltper_freq_i < 24000000 + 250000)
	{
		r_freq = 24000000;
	}
	else if(muiltper_freq_i > 24500000 - 250000 && muiltper_freq_i < 24500000 + 250000)
	{
		r_freq = 24500000;
	}
	else if(muiltper_freq_i > 25000000 - 250000 && muiltper_freq_i < 25000000 + 250000)
	{
		r_freq = 25000000;
	}
	else if(muiltper_freq_i > 25500000 - 250000 && muiltper_freq_i < 25500000 + 250000)
	{
		r_freq = 25500000;
	}
	else if(muiltper_freq_i > 26000000 - 250000 && muiltper_freq_i < 26000000 + 250000)
	{
		r_freq = 26000000;
	}
	else if(muiltper_freq_i > 26500000 - 250000 && muiltper_freq_i < 26500000 + 250000)
	{
		r_freq = 26500000;
	}
	else if(muiltper_freq_i > 27000000 - 250000 && muiltper_freq_i < 27000000 + 250000)
	{
		r_freq = 27000000;
	}
	else if(muiltper_freq_i > 27500000 - 250000 && muiltper_freq_i < 27500000 + 250000)
	{
		r_freq = 27500000;
	}
	else if(muiltper_freq_i > 28000000 - 250000 && muiltper_freq_i < 28000000 + 250000)
	{
		r_freq = 28000000;
	}
	else if(muiltper_freq_i > 28500000 - 250000 && muiltper_freq_i < 28500000 + 250000)
	{
		r_freq = 28500000;
	}
	else if(muiltper_freq_i > 29000000 - 250000 && muiltper_freq_i < 29000000 + 250000)
	{
		r_freq = 29000000;
	}
	else if(muiltper_freq_i > 29500000 - 250000 && muiltper_freq_i < 29500000 + 250000)
	{
		r_freq = 29500000;
	}
	else if(muiltper_freq_i > 30000000 - 250000 && muiltper_freq_i < 30000000 + 250000)
	{
		r_freq = 30000000;
	}
	else if(muiltper_freq_i > 30500000 - 250000 && muiltper_freq_i < 30500000 + 250000)
	{
		r_freq = 30500000;
	}
//	else
//	{
//		r_freq = muiltper_freq_i;
//	}
	return  r_freq;
}

uint32_t Calculate_Stable2(uint32_t muiltper_freq)
{
	uint32_t muiltper_freq_i;
	uint32_t r_freq;
	
	//muiltper_freq_i = (uint32_t)((double)muiltper_freq*64000)/100000*100000;
	muiltper_freq_i = muiltper_freq;
	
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
