/* Introduce ----------------------------------------- *
	2024省赛
	更新：CH0和CH1
	存档（未更新）： 更新相位和时延
		时延针对于 Sm 载波信号 和 调制信号
		初相针对于 Sm 载波信号
	更新：更新相位和时延
		时延针对于 Sm 载波信号 和 调制信号
		初相针对于 Sm 载波信号
	更新：幅值为1023mV为单位
	CH1->SD载波
	CH0->SD调制
	CH2->SM载波
	CH3->SM调制
	拟合：二维数组存储数据 对应查找RMS
	修改：继电器引脚修改为 PB1 PB2
	拟合：取消数组拟合 使用多项式拟合数据
 ----------------------------------------------------- */
/* Include ------------------------------------------- */
#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"
#include "FFTInc.h"
#include "arm_math.h"
/* User Temp Include --------------------------------- */
#include "LED.h"
/* LWX BSP Driver Lib -------------------------------- */
#include "BSP_LWX_Signal_Relay.h"
#include "BSP_LWX_DC.h"
#include "BSP_LWX_9959.h"
/* User Define --------------------------------------- */
/* User Variable ------------------------------------- */
/* 载波信号  1 2-------------------------------------- */
double Carrier_Freq = 40000000; //CH1 CH2 载波频率控制
uint16_t Carrier_Ampl = 1000; //载波幅值  共用
//CH1 直达载波信号
double SD_Carrier_Phase = 0;//初始化为0 后不修改
//CH2 多径载波信号 
double SM_Carrier_Phase = 0;//初始化为0 后控制时延和初相
double Atten_mult = 0;      //需要衰减 衰减载波幅值
double AM_Signal_Ampl = 512;//直达信号与多径信号幅值 (调制度)  共用幅值 一起调制度
/* 调制信号  0 3-------------------------------------- */
//CH0 直达信号
double SD_AM_Freq = 2000000;//直达信号频率不变2M
double SD_AM_Phase =0;//直达信号相位不变
//CH3 多径信号
double SM_AM_Freq = 2000000;//多径信号频率不变2M
double SM_AM_Phase = 0;//初始化一次 后需修改
double SM_ChuPhase = 0;//初相
double SM_ShiPhase = 0;//时延
//UART_HMI
unsigned char hexArray[4];
extern uint8_t Serial_RxPacket[4];				//定义接收数据包数组
extern uint8_t Serial_RxFlag;					//定义接收数据包标志位
extern uint16_t UART1_Flag;
extern uint16_t Wave_Type;//Global Variable

//		 //行 列
//		//rms freq
double SD_CH1_RMS[10][11]={
{64	,	63	,	60	,	59	,	58	,	58	,	59	,	61	,	63	,	64	,	65  }, //100
{130	,	125	,	121	,	117	,	116	,	117	,	119	,	123	,	125	,	128	,	132 }, //200
{193	,	188	,	181	,	176	,	174	,	175	,	179	,	184	,	188	,	192	,	197 }, //300
{258	,	251	,	244	,	237	,	235	,	238	,	244	,	251	,	257	,	262	,	268 }, //400
{326	,	312	,	302	,	295	,	292	,	295	,	302	,	311	,	319	,	325	,	333 }, //500
{389	,	374	,	363	,	354	,	351	,	354	,	363	,	373	,	383	,	391	,	400 }, //600
{453	,	439	,	425	,	415	,	411	,	415	,	426	,	438	,	450	,	460	,	471 }, //700
{519	,	503	,	487	,	476	,	472	,	477	,	489	,	503	,	517	,	528	,	541 }, //800
{584	,	565	,	547	,	533	,	529	,	534	,	548	,	565	,	579	,	592	,	607 }, //900
{658	,	632	,	612	,	597	,	591	,	598	,	614	,	633	,	650	,	664	,	680 } //1000
}; //rms freq

double SM_CH2_RMS[10][11]={
{ 65	,	63	,	60	,	58	,	57	,	57	,	57	,	59	,	60	,	61	,	63 }, //100
{ 130	,	126	,	121	,	117	,	114	,	115	,	116	,	119	,	121	,	124	,	127}, //200
{ 193	,	187	,	180	,	175	,	172	,	173	,	176	,	181	,	185	,	188	,	192}, //300
{ 258	,	250	,	241	,	234	,	230	,	231	,	236	,	242	,	247	,	251	,	257}, //400
{ 326	,	316	,	305	,	295	,	291	,	292	,	298	,	305	,	312	,	318	,	325}, //500
{ 389	,	378	,	364	,	353	,	348	,	349	,	356	,	365	,	373	,	380	,	388}, //600
{ 453	,	440	,	424	,	411	,	405	,	407	,	415	,	458	,	453	,	441	,	451}, //700
{ 519	,	503	,	485	,	471	,	463	,	466	,	475	,	486	,	497	,	506	,	517}, //800
{ 584	,	565	,	547	,	530	,	522	,	524	,	535	,	548	,	560	,	570	,	583}, //900
{ 658	,	632	,	609	,	591	,	584	,	586	,	596	,	610	,	624	,	636	,	651}, //1000
};


/* User Extern --------------------------------------- */

/* User Function ------------------------------------- */
uint8_t RxData;
long hexArrayToDecimal(unsigned char hexArray[4]) {                 //16进制 转 10 进制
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
void AD9959_All_Init(void);
double Atten_mult_num(double input);
double Shi_Phase(double input);//时延计算函数->调制波
double Shi_Phase1(double input,double Freq);//时延计算函数->载波
double SD_CH1_VPP_TO_RMS(double Freq,uint32_t input_RMS);
double SM_CH2_VPP_TO_RMS(double Freq,uint32_t input_RMS);
double SD_AM_SetDegree(double inputPresent);//直达调制信号
double SM_AM_SetDegree(double inputPresent);//多径调制信号
/* Main ---------------------------------------------- */
int main(void)
{
	//Serial_Printf(USART3,"");
	delay_init(168);
	uart_init(115200);
	delay_ms(500);//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。
	//LED_Init();
	Signal_Relay_Init();//PC6 PC7
//	DC12_Init();
//	DC12_Set(506,506);
	AD9959_All_Init();
	while(1)
	{
		if (Serial_GetRxFlag() == 1)	//如果接收到数据包
		{
			//printf("123");
			if(UART1_Flag == 1)//0xEA //载波调节有效值
			{
				unsigned char hexArrayy[4]={Serial_RxPacket[3],Serial_RxPacket[2],Serial_RxPacket[1],Serial_RxPacket[0]};
				long decimalValue1 = hexArrayToDecimal(hexArrayy);
				Carrier_Ampl = decimalValue1;
				
				AD9959_Set_Amp(CH1, (uint16_t)(SD_CH1_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)));//SD载波 		//设置通道1幅度控制值1023，范围0~1023
				AD9959_Set_Amp(CH2, (uint16_t)(SM_CH2_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)));//SM载波 		//设置通道2幅度控制值1023，范围0~1023
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			else if(UART1_Flag == 2)//0xBB //载波调节频率
			{
				unsigned char hexArrayy[4]={Serial_RxPacket[3],Serial_RxPacket[2],Serial_RxPacket[1],Serial_RxPacket[0]};
				long decimalValue1 = hexArrayToDecimal(hexArrayy);
				Carrier_Freq = decimalValue1;
				
				AD9959_Set_Fre(CH1, (uint32_t)Carrier_Freq);//SD载波		//设置通道1频率100000Hz
				AD9959_Set_Fre(CH2, (uint32_t)Carrier_Freq);//SM载波		//设置通道2频率100000Hz
				//IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
				AD9959_Set_Amp(CH1, (uint16_t)(SD_CH1_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)));//SD载波 		//设置通道1幅度控制值1023，范围0~1023
				AD9959_Set_Amp(CH2, (uint16_t)(SM_CH2_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)));//SM载波 		//设置通道2幅度控制值1023，范围0~1023
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			else if(UART1_Flag == 3)//0xCC //直达信号AM调制度  直达与多径同变化
			{
				unsigned char hexArrayy[4]={Serial_RxPacket[3],Serial_RxPacket[2],Serial_RxPacket[1],Serial_RxPacket[0]};
				long decimalValue1 = hexArrayToDecimal(hexArrayy);
				AM_Signal_Ampl = decimalValue1;//修改SD,SM调制（调制度）幅值
				AD9959_Set_Amp(CH0, (uint16_t)(SD_AM_SetDegree(AM_Signal_Ampl)));//SD调制 		//设置通道1幅度控制值1023，范围0~1023
				AD9959_Set_Amp(CH3, (uint16_t)(SM_AM_SetDegree(AM_Signal_Ampl)));//SM调制 		//设置通道3幅度控制值1023，范围0~1023
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			else if(UART1_Flag == 4)//0xDD //多径信号衰减
			{
				unsigned char hexArrayy[4]={Serial_RxPacket[3],Serial_RxPacket[2],Serial_RxPacket[1],Serial_RxPacket[0]};
				long decimalValue1 = hexArrayToDecimal(hexArrayy);
				Atten_mult = decimalValue1;//获取2dB
				Atten_mult = Atten_mult_num(Atten_mult);//修改SM载波衰减
				
				AD9959_Set_Amp(CH2, (uint16_t)(Atten_mult));//SM载波 		//设置通道3幅度控制值1023，范围0~1023
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			else if(UART1_Flag == 5)//0xEE //多径信号时延   //控制载波和调制的时延
			{
				unsigned char hexArrayy[4]={Serial_RxPacket[3],Serial_RxPacket[2],Serial_RxPacket[1],Serial_RxPacket[0]};
				long decimalValue1 = hexArrayToDecimal(hexArrayy);
				SM_ShiPhase = decimalValue1;//输入80ns
				//Shi_Phase(SM_ShiPhase);//输入80ns转换为2M(500ns)*360 ->dergee
				//调制波时延固定500ns
				AD9959_Set_Phase(CH3, (uint32_t)((360.0 - (Shi_Phase(SM_ShiPhase))) * 16383.0/360.0));//SM调制					//设置通道3相位控制值12288(270度)，范围0~16383
				//载波时延周期为频率分之一
				AD9959_Set_Phase(CH2, (uint32_t)((360.0 - (Shi_Phase1(SM_ShiPhase,Carrier_Freq) + SM_ChuPhase + 15))*16383.0/360.0));//SM载波			//设置通道2相位控制值8192(180度)，范围0~16383.
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			else if(UART1_Flag == 6)//0xAB //多径信号初相 去设置
			{
				unsigned char hexArrayy[4]={Serial_RxPacket[3],Serial_RxPacket[2],Serial_RxPacket[1],Serial_RxPacket[0]};
				long decimalValue1 = hexArrayToDecimal(hexArrayy);
				SM_ChuPhase = decimalValue1;
				//只控制载波初相                  //计算载波时延                         //载波初相
				AD9959_Set_Phase(CH2, (uint32_t)((360.0 - (Shi_Phase1(SM_ShiPhase,Carrier_Freq) + SM_ChuPhase + 8)) * 16383.0/360.0));//SM载波			//设置通道2相位控制值8192(180度)，范围0~16383.
				IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
			}
			if(Wave_Type == 1)//CW
			{
				Signal_Relay_ON();
			}else if(Wave_Type == 2)//AM
			{
				Signal_Relay_OFF();
			}
		}
	}
}


void AD9959_All_Init(void)
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	AD9959_Set_Fre(CH1, (uint32_t)Carrier_Freq);//SD载波	//设置通道0频率100000Hz
	AD9959_Set_Fre(CH0, (uint32_t)SD_AM_Freq);//SD调制	//设置通道1频率100000Hz
	AD9959_Set_Fre(CH2, (uint32_t)Carrier_Freq);//SM载波	//设置通道2频率100000Hz
	AD9959_Set_Fre(CH3, (uint32_t)SM_AM_Freq);//SM调制	//设置通道3频率100000Hz
		
	AD9959_Set_Amp(CH1, (uint16_t)(uint16_t)(SD_CH1_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)));//SD载波 			//设置通道0幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH0, (uint16_t)(SD_AM_SetDegree(AM_Signal_Ampl)));//SD调制 		//设置通道1幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH2, (uint16_t)(uint16_t)(SM_CH2_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)));//SM载波			//设置通道2幅度控制值1023，范围0~1023
	AD9959_Set_Amp(CH3, (uint16_t)(SM_AM_SetDegree(AM_Signal_Ampl)));//SM调制 		//设置通道3幅度控制值1023，范围0~1023

	AD9959_Set_Phase(CH1, (uint32_t)(SD_Carrier_Phase*16383.0/360.0));//SD载波			//设置通道0相位控制值0(0度)，范围0~16383
	AD9959_Set_Phase(CH0, (uint32_t)(SD_AM_Phase*16383.0/360.0));//SD调制			//设置通道1相位控制值4096(90度)，范围0~16383
	//AD9959_Set_Phase(CH2, (uint32_t)(SM_Carrier_Phase*16383.0/360.0));//SM载波			//设置通道2相位控制值8192(180度)，范围0~16383.
	AD9959_Set_Phase(CH2, (uint32_t)((360.0 - (Shi_Phase1(SM_ShiPhase,Carrier_Freq) + SM_ChuPhase + 8))*16383.0/360.0));//SM载波			//设置通道2相位控制值819
	AD9959_Set_Phase(CH3, (uint32_t)(SM_AM_Phase*16383.0/360.0));//SM调制	//设置通道3相位控制值12288(270度)，范围0~16383
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
}
double Atten_mult_num(double input)//衰减函数
{
	double Carrier_Voltage = 0;
	double fm = 0;
	input = input/20.0;
	fm = powf(10,input);
	Carrier_Voltage = SM_CH2_VPP_TO_RMS(Carrier_Freq,Carrier_Ampl)/fm;
	return Carrier_Voltage;
}
double Shi_Phase(double input)//时延计算函数->调制波
{
	double output = 0;
	output = input * 360.0 / 500.0 ;
	return output;
}
double Shi_Phase1(double input,double Freq)//时延计算函数->载波
{
	double output = 0;
	double temp1 = 0; 
	int temp2 = 0;
	double period = 0;
	period = Freq / 1000000.0;//输入35MHz 为35
	period = 1000.0 / period;//1000 / 35 = 28.57
	temp1 = input / period;//保留小数
	temp2 = (int)input / (int)period;//保留整数
	output = temp1 - (double)temp2;//取小数
	output = output * 360.0;//输出结果
	return output;
}
double SD_CH1_VPP_TO_RMS(double Freq,uint32_t input_RMS)//直达载波有效值 1 
{
	double Output1 = 0;
	uint16_t rms = input_RMS/100;
	uint16_t freq = Freq/1000000;
	/*
	if(Freq >= 30000000 && Freq <= 30999999)//30MHz
	{
		Output1 = 0.37496969696969695*x+-1.133333333333303;//+6.062622356517018e-22*x*x*x*x*x*x*x*x*x-3.1919702601612094e-18*x*x*x*x*x*x*x*x+7.154443743679627e-15*x*x*x*x*x*x*x-8.919806277237965e-12*x*x*x*x*x*x+6.780311323977562e-9*x*x*x*x*x-0.0000032368952832705637*x*x*x*x+0.0009621604212334033*x*x*x-0.1697861413289234*x*x+16.578237897886567*x-590.000707302309;
		return Output1;
	}
	else if(Freq >= 31000000 && Freq <= 31999999)//31MHz
	{
		Output1 = 0.37806060606060604*x+-1.133333333333303;//-7.716059297633722e-23*x*x*x*x*x*x*x*x*x+1.3640908901225821e-19*x*x*x*x*x*x*x*x+2.285047713025683e-16*x*x*x*x*x*x*x-8.774301775058135e-13*x*x*x*x*x*x+1.0708100496108822e-9*x*x*x*x*x-6.847482514097333e-7*x*x*x*x+0.0002496528621582008*x*x*x-0.05111491331653638*x*x+6.011163025971608*x-212.00001417505501;
		return Output1;
	}
	else if(Freq >= 32000000 && Freq <= 32999999)//32MHz
	{
		Output1 = 0.37987878787878787*x+-1.3333333333333486;//+4.546967552944755e-22*x*x*x*x*x*x*x*x*x-2.423119931917885e-18*x*x*x*x*x*x*x*x+5.48364109907141e-15*x*x*x*x*x*x*x-6.888553474032047e-12*x*x*x*x*x*x+5.267282692749157e-9*x*x*x*x*x-0.000002526321460047247*x*x*x*x+0.0007537497272416917*x*x*x-0.13339572140839004*x*x+13.225313395685186*x-465.0005677823883;
		return Output1;
	}
	else if(Freq >= 33000000 && Freq <= 33999999)//33MHz
	{
		Output1 = 0.38296969696969696*x+-1.1333333333333484;//+1.1133178425015192e-21*x*x*x*x*x*x*x*x*x-5.625010462866235e-18*x*x*x*x*x*x*x*x+1.2164042905112322e-14*x*x*x*x*x*x*x-1.47097473852605e-11*x*x*x*x*x*x+1.0902355755587793e-8*x*x*x*x*x-0.000005101042650887425*x*x*x*x+0.0014935795710211356*x*x*x-0.2608634249585402*x*x+25.016850553460475*x-899.0011893673822;
		return Output1;
	}
	else if(Freq >= 34000000 && Freq <= 34999999)//34MHz
	{
		Output1 =  0.39181818181818184*x+-1.4;//+4.298948098430204e-22*x*x*x*x*x*x*x*x*x-2.3015904916700234e-18*x*x*x*x*x*x*x*x+5.259927479227475e-15*x*x*x*x*x*x*x-6.704174801821548e-12*x*x*x*x*x*x+5.22271421161965e-9*x*x*x*x*x-0.00000256037766523259*x*x*x*x+0.0007823662961303302*x*x*x-0.14182365895111615*x*x+14.35882100902215*x-515.0004150503158;
		return Output1;
	}
	else if(Freq >= 35000000 && Freq <= 35999999)//35MHz
	{
		Output1 =  0.4086666666666667*x+-1.8666666666666516;//+5.291016686655049e-22*x*x*x*x*x*x*x*x*x-2.7728230704879982e-18*x*x*x*x*x*x*x*x+6.224218101496001e-15*x*x*x*x*x*x*x-7.817374804814251e-12*x*x*x*x*x*x+6.0191764026201376e-9*x*x*x*x*x-0.0000029249800521082415*x*x*x*x+0.000888427079840184*x*x*x-0.1605159384176129*x*x+16.152613576882956*x-582.0006600440273;
		return Output1;
	}
	else if(Freq >= 36000000 && Freq <= 36999999)//36MHz
	{
		Output1 =  0.4266666666666667*x+-1.466666666666697;//+8.129421307748253e-22*x*x*x*x*x*x*x*x*x-4.0848274119367844e-18*x*x*x*x*x*x*x*x+8.826566782975452e-15*x*x*x*x*x*x*x-1.07170285270551e-11*x*x*x*x*x*x+8.011509256951536e-9*x*x*x*x*x-0.0000037951591767774147*x*x*x*x+0.0011279048329601263*x*x*x-0.20007288725411515*x*x+19.670999779457016*x-706.0007060757046;
		return Output1;
	}
	else if(Freq >= 37000000 && Freq <= 37999999)//37MHz
	{
		Output1 = 0.44781818181818184*x+-1.6;//+9.28683753931692e-22*x*x*x*x*x*x*x*x*x-4.687510185858934e-18*x*x*x*x*x*x*x*x+1.0159908668587781e-14*x*x*x*x*x*x*x-1.2354885472470457e-11*x*x*x*x*x*x+9.236481309510304e-9*x*x*x*x*x-0.000004370337507709577*x*x*x*x+0.0012963475560198974*x*x*x-0.22950688318865442*x*x+22.44776197386401*x-809.0011428201842;
		return Output1;
	}
	else if(Freq >= 38000000 && Freq <= 38999999)//38MHz
	{
		Output1 =  0.4655151515151515*x+-1.533333333333303;//+2.1467200789772456e-21*x*x*x*x*x*x*x*x*x-1.0756472211572305e-17*x*x*x*x*x*x*x*x+2.3095121933742328e-14*x*x*x*x*x*x*x-2.7760820546959552e-11*x*x*x*x*x*x+2.0471839676860257e-8*x*x*x*x*x-0.000009537724326065446*x*x*x*x+0.0027825661557721905*x*x*x-0.4845869236761643*x*x+45.85916485229406*x-1663.0026420463896;
		return Output1;
	}
	else if(Freq >= 39000000 && Freq <= 39999999)//39MHz
	{
		Output1 = 0.47854545454545455*x+-1;//-8.338865429615166e-21*x*x*x*x*x*x*x*x*x+4.350704534654404e-17*x*x*x*x*x*x*x*x-9.781403292071407e-14*x*x*x*x*x*x*x+1.2384260481381284e-10*x*x*x*x*x*x-9.676448969152731e-8*x*x*x*x*x+0.00004801992766887979*x*x*x*x-0.014975354472045375*x*x*x+2.787477340645046*x*x-274.0926630455177*x+10650.011567064214;
		return Output1;
	}
	else if(Freq >= 40000000 && Freq <= 40999999)//40MHz
	{
		Output1 = 0.4915151515151515*x+-1.1333333333333484;//+1.2097690152029954e-21*x*x*x*x*x*x*x*x*x-6.302096537748784e-18*x*x*x*x*x*x*x*x+1.403888331876657e-14*x*x*x*x*x*x*x-1.7463573554728213e-11*x*x*x*x*x*x+1.3286382538794925e-8*x*x*x*x*x-0.000006363181953365396*x*x*x*x+0.0019005170567962754*x*x*x-0.3373160955555806*x*x+32.71221282118651*x-1186.0015169913163;
		return Output1;
	}
	*/
	Output1 = SD_CH1_RMS[rms-1][freq-30]; 
	return Output1;
}
double SM_CH2_VPP_TO_RMS(double Freq,uint32_t input_RMS)//多径载波有效值 2
{
	double Output1 = 0;
	uint16_t rms = input_RMS/100;
	uint16_t freq = Freq/1000000;
	
	/*
	
	if(Freq >= 30000000 && Freq <= 30999999)//30MHz
	{
		Output1 =  0.43927272727272726*x+-1.6;
		return Output1;
	}
	else if(Freq >= 31000000 && Freq <= 31999999)//31MHz
	{
		//Output1 = +3.7287476735371906e-30*x*x*x*x*x*x*x*x*x*x*x*x-3.060959171214623e-26*x*x*x*x*x*x*x*x*x*x*x+1.1192484946397632e-22*x*x*x*x*x*x*x*x*x*x-2.4046486852358986e-19*x*x*x*x*x*x*x*x*x+3.371442404709503e-16*x*x*x*x*x*x*x*x-3.2393791841507065e-13*x*x*x*x*x*x*x+2.178990312965e-10*x*x*x*x*x*x-1.0293239473557409e-7*x*x*x*x*x+0.000033709332245112795*x*x*x*x-0.007414553057390033*x*x*x+1.0309374149515624*x*x-80.04513322620879*x+2617.435846230792;
		Output1 =0.4598787878787879*x+-2.1333333333333484;
		return Output1;
	}
	else if(Freq >= 32000000 && Freq <= 32999999)//32MHz
	{
		Output1 =  0.4826060606060606*x+-2.3333333333333486;//+3.526345057935233e-30*x*x*x*x*x*x*x*x*x*x*x*x-2.871994368223894e-26*x*x*x*x*x*x*x*x*x*x*x+1.0398603343745539e-22*x*x*x*x*x*x*x*x*x*x-2.2072949144208176e-19*x*x*x*x*x*x*x*x*x+3.0500508171179306e-16*x*x*x*x*x*x*x*x-2.880457417125653e-13*x*x*x*x*x*x*x+1.8990309044030141e-10*x*x*x*x*x*x-8.767726855788383e-8*x*x*x*x*x+0.00002799283489974919*x*x*x*x-0.005991431134876249*x*x*x+0.8100489166742623*x*x-61.11496933350189*x+1953.9901445627609;
		return Output1;
	}
	else if(Freq >= 33000000 && Freq <= 33999999)//33MHz
	{
		Output1 =0.5110303030303031*x+-2.266666666666697;//+9.481563709510024e-30*x*x*x*x*x*x*x*x*x*x*x*x-7.802541380781996e-26*x*x*x*x*x*x*x*x*x*x*x+2.862241958081969e-22*x*x*x*x*x*x*x*x*x*x-6.174399270649737e-19*x*x*x*x*x*x*x*x*x+8.69953613995972e-16*x*x*x*x*x*x*x*x-8.407207115566852e-13*x*x*x*x*x*x*x+5.692559218991877e-10*x*x*x*x*x*x-2.7087976699077973e-7*x*x*x*x*x+0.00008940965174772904*x*x*x*x-0.019826993727428213*x*x*x+2.7791593302672952*x*x-218.04136008298767*x+7154.075129585492;
		return Output1;
	}
	else if(Freq >= 34000000 && Freq <= 34999999)//34MHz
	{
		Output1 = 0.5463636363636364*x+-2;//+7.26852627906511e-30*x*x*x*x*x*x*x*x*x*x*x*x-5.947652254042858e-26*x*x*x*x*x*x*x*x*x*x*x+2.1672425102837494e-22*x*x*x*x*x*x*x*x*x*x-4.638801553491079e-19*x*x*x*x*x*x*x*x*x+6.47765896449242e-16*x*x*x*x*x*x*x*x-6.197097446601067e-13*x*x*x*x*x*x*x+4.149477438829286e-10*x*x*x*x*x*x-1.9508086048596524e-7*x*x*x*x*x+0.00006357578549686813*x*x*x*x-0.013916050609917349*x*x*x+1.925876350168113*x*x-149.17685285338544*x+4850.190815593131;
		return Output1;
	}
	else if(Freq >= 35000000 && Freq <= 35999999)//35MHz
	{
		Output1 =  0.589030303030303*x+-2.0666666666666513;//-4.494258207494443e-30*x*x*x*x*x*x*x*x*x*x*x*x+3.6570365229195067e-26*x*x*x*x*x*x*x*x*x*x*x-1.3276454170627445e-22*x*x*x*x*x*x*x*x*x*x+2.8381479954280606e-19*x*x*x*x*x*x*x*x*x-3.9702627366994693e-16*x*x*x*x*x*x*x*x+3.8187216442743887e-13*x*x*x*x*x*x*x-2.5810659945813554e-10*x*x*x*x*x*x+1.2300927008698447e-7*x*x*x*x*x-0.00004080437183299994*x*x*x*x+0.009122102194096763*x*x*x-1.291931345193252*x*x+103.11087553796362*x-3397.913067333128;
		return Output1;
	}
	else if(Freq >= 36000000 && Freq <= 36999999)//36MHz
	{
		Output1 = 0.6362424242424243*x+-1.3333333333333486;//-2.3003006577318893e-30*x*x*x*x*x*x*x*x*x*x*x*x+1.879798430847275e-26*x*x*x*x*x*x*x*x*x*x*x-6.86441616252473e-23*x*x*x*x*x*x*x*x*x*x+1.478692453351177e-19*x*x*x*x*x*x*x*x*x-2.088539733609321e-16*x*x*x*x*x*x*x*x+2.0324599674358979e-13*x*x*x*x*x*x*x-1.3927283016215968e-10*x*x*x*x*x*x+6.741461640119437e-8*x*x*x*x*x-0.000022743543789598805*x*x*x*x+0.0051742937946731345*x*x*x-0.7454807429228606*x*x+60.61777836997977*x-2017.1604077818713;
		return Output1;
	}
	else if(Freq >= 37000000 && Freq <= 37999999)//37MHz
	{
		Output1 =  0.685030303030303*x+-2.6666666666666514;//-2.8841509301163453e-30*x*x*x*x*x*x*x*x*x*x*x*x+2.3492008581259162e-26*x*x*x*x*x*x*x*x*x*x*x-8.543627250105382e-23*x*x*x*x*x*x*x*x*x*x+1.831308385831203e-19*x*x*x*x*x*x*x*x*x-2.571319923775604e-16*x*x*x*x*x*x*x*x+2.4850444237689583e-13*x*x*x*x*x*x*x-1.689473390782437e-10*x*x*x*x*x*x+8.106207871495288e-8*x*x*x*x*x-0.00002708760531495046*x*x*x*x+0.006100746402812819*x*x*x-0.8699654207653615*x*x+69.97955099701989*x-2309.41415499861;
		return Output1;
	}
	else if(Freq >= 38000000 && Freq <= 38999999)//38MHz
	{
		Output1 = 0.7253333333333334*x+-2.3333333333333486;//-3.0461875266159574e-31*x*x*x*x*x*x*x*x*x*x*x*x+2.204961181044124e-27*x*x*x*x*x*x*x*x*x*x*x-7.049132215356744e-24*x*x*x*x*x*x*x*x*x*x+1.3201694856502796e-20*x*x*x*x*x*x*x*x*x-1.6253607553951636e-17*x*x*x*x*x*x*x*x+1.4043037907117354e-14*x*x*x*x*x*x*x-8.881217046995949e-12*x*x*x*x*x*x+4.198564195982141e-9*x*x*x*x*x-0.0000014704346743471125*x*x*x*x+0.00036409720082111594*x*x*x-0.05837530477332383*x*x+5.692238120329803*x-190.88320884077177;
		return Output1;
	}
	else if(Freq >= 39000000 && Freq <= 39999999)//39MHz
	{
		Output1 = 0.7571515151515151*x+-2.133333333333303;//-1.2642989583105657e-30*x*x*x*x*x*x*x*x*x*x*x*x+1.0316829639211232e-26*x*x*x*x*x*x*x*x*x*x*x-3.7719580249403543e-23*x*x*x*x*x*x*x*x*x*x+8.16302521664596e-20*x*x*x*x*x*x*x*x*x-1.1630469788367666e-16*x*x*x*x*x*x*x*x+1.1468833621595688e-13*x*x*x*x*x*x*x-7.999861301038893e-11*x*x*x*x*x*x+3.95761425414554e-8*x*x*x*x*x-0.00001368456603973061*x*x*x*x+0.0031943544649407525*x*x*x-0.4717535273827122*x*x+39.412568139555304*x-1328.7659603411612;
		return Output1;
	}
	else if(Freq >= 40000000 && Freq <= 40999999)//40MHz
	{
		Output1 = 0.788060606060606*x+-2.333333333333303;//+9.422831317042739e-31*x*x*x*x*x*x*x*x*x*x*x*x-7.574712362270874e-27*x*x*x*x*x*x*x*x*x*x*x+2.6909914487906425e-23*x*x*x*x*x*x*x*x*x*x-5.560794152256383e-20*x*x*x*x*x*x*x*x*x+7.40269497609637e-17*x*x*x*x*x*x*x*x-6.64256586221059e-14*x*x*x*x*x*x*x+4.0853112477351313e-11*x*x*x*x*x*x-1.7174358284808685e-8*x*x*x*x*x+0.000004837803802394652*x*x*x*x-0.0008778864920011213*x*x*x+0.09597821571818997*x*x-5.108906367225263*x+132.0603497925341;
		return Output1;
	}
	*/
	Output1 = SM_CH2_RMS[rms-1][freq-30]; 
	return Output1;
}
double SD_AM_SetDegree(double inputPresent)//直达调制信号
{
	double output = 0;
	double x = 0;
	x = inputPresent;
	output = 7.742567334946991*x+59.02282736263787;
	return  output;
}
double SM_AM_SetDegree(double inputPresent)//多径调制信号
{
	double output = 0;
	double x = 0;
	x = inputPresent;
	output = 7.794423526522973*x+50.86644380425232;
	return  output;
}






