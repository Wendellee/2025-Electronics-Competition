/* Introduce ----------------------------------------- *
	
 ----------------------------------------------------- */
 /* Include ------------------------------------------- */
#include "BSP_AD9910.h"
/* User Temp Include --------------------------------- */
/* LWX BSP Driver Lib -------------------------------- */
/* User Define --------------------------------------- */
// 初始化的单频频率
uint32_t fre_data[] = {0, 1, 10, 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000, 5000000, 10000000, 50000000, 100000000, 200000000, 300000000, 380000000, 400000000, 420000000};
// 初始化的单频幅度
int amp_data[] = {0,1023,2047,4095,8191,9215,10239,11263,12287,13311,14335,15359,16383};
// 初始化的单频相位
int pha_data[] = {0,90,180,270,360};

// 并口的偏移量
int offset_fre[64] = {0, 1000, 2000, 4000, 8000, 10000, 20000, 40000, 60000};
// 并口的增益
int gain[64] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
/* User Variable ------------------------------------- */
u8 Profile_All[8];																									// Profile的暂存位置

u8 CFR3[]={0x05,0x0F,0x41,0x50}; 																		// CFR3控制功能寄存器3   时钟倍频40倍  基础时钟25M   最终时钟=1 000 000 000 Hz
u8 Assist_DAC[]={0x00,0x00,0x00,0x7F};															// 辅助DAC输出  默认0x7f

u8 DRL[]={0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};									// 数字斜坡限值				0x0B
u8 DRS[]={0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};									// 数字斜坡步长				0x0C
u8 DRR[]={0x00,0x00,0x00,0x00};																			// 数字斜坡速率				0x0D

u8 CFR1[]={0x00,0x40,0x00,0x00};							// 开启AD9910反Sinc滤波器
u8 CFR2[]={0x00,0x40,0x08,0x30};              // 并行端口使能 其中当CFR2[3]=0x30时，并行口的频率位设置频率*2^0  , 当 CFR2[3]=0x33时，并行口的频率位设置频率*2^3;


u8 FTW[]={0x00,0x00,0xa7,0xc6};
u8 ASF[]={0x00,0x00,0x00,0x00};
/* User Extern --------------------------------------- */
/* User Function ------------------------------------- */
//---------------------------------------------------------------------------------------------------------------------------------
// void GPIO_Init_AD9910(void)
// 函数功能: AD9910引脚配置函数
// 入口参数: 无
// 返回参数: 无
// 全局变量: 无
// 调用模块: 无
// 注意事项: 无
//---------------------------------------------------------------------------------------------------------------------------------
void GPIO_Init_AD9910(void)
{
	GPIO_InitTypeDef  GPIO_Structure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG,ENABLE);
    //GPIOB
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOB,&GPIO_Structure);
	//GPIOD
    GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOD,&GPIO_Structure);
    //GPIOG
	GPIO_Structure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_Structure.GPIO_OType = GPIO_OType_PP;
	GPIO_Structure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_Structure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Structure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOG,&GPIO_Structure);
		
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void Write_8bit(u8 dat)	
//函数功能:AD9910串行口写入数据
//入口参数:dat      8位数据														
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void Write_8bit(u8 dat)																							
{
	u8 i , com;
	com=0x80;
	AD9910_SCK_Clr;
	for(i=0;i<8;i++)
	{
		if( (dat & com)==0)  AD9910_SDI_Clr;else AD9910_SDI_Set;
		AD9910_SCK_Set;
		com=com >> 1;
		AD9910_SCK_Clr;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void Write_32bit(u32 dat)	
//函数功能:AD9910串行口写入数据
//入口参数:dat      32位数据														
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void Write_32bit(u32 dat)																							
{
	u8 i ;
	u32 com;
	com = 0x80000000;
	AD9910_SCK_Clr;
	
	for(i=0; i < 32; i++)
	{
		if( (dat & com) == 0) 
			AD9910_SDI_Clr;
		else 
			AD9910_SDI_Set;
		
		AD9910_SCK_Set;
		com = com >> 1;
		AD9910_SCK_Clr;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void AD9910_Init(void)
//函数功能:AD9910时钟的设置和辅助DAC设置 以及AD9910复位
//入口参数:无
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void AD9910_Init(void)																							 
{
	int j;
	AD9910_MRT_Set;																	// MRT置1
	AD9910_MRT_Clr;																	// MRT置0     复位AD9910
	
	AD9910_CSN_Clr;																	// CSN置0			开片选
	Write_8bit(0x02);																// 选择0x02地址            CFR3寄存器写入数据		CFR3是控制时钟倍频之类的寄存器   
	for(j=0;j<4;j++)
	{
		Write_8bit(CFR3[j]);
	}
	AD9910_CSN_Set;																	// CSN置1			关片选
	delay_us (10);
	
	AD9910_CSN_Clr;																	// CSN置0			开片选
	Write_8bit(0x03);																// 选择0x03地址            辅助DAC控制写入数据	 控制DAC输出的幅度														
	for(j=0;j<4;j++)
	{
		Write_8bit(Assist_DAC[j]);
	}
	AD9910_CSN_Set;																	// CSN置1			关片选
	
	delay_us (10);
	AD9910_IUP_Clr;																	// 更新AD9910输出
	delay_us (10);
	AD9910_IUP_Set;
	delay_us (10);
	AD9910_IUP_Clr;
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void AD9910_Singal_Profile_Init(void)
//函数功能:AD9910单频Profile初始化
//入口参数:无
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void AD9910_Singal_Profile_Init(void)
{
	int j;
	
	u8 CFR1[]={0x00,0x40,0x00,0x00};								// 开启AD9910反Sinc滤波器					                              
	u8 CFR2[]={0x01,0x40,0x08,0x20};								// 使能单频Profiles调制幅度 （SYNC_CLK使能	PDCLK使能		同步时序验证禁用——这些是默认的）
	
	AD9910_CSN_Clr;
	Write_8bit(0x00);																// 将单频模式的CFR1[]写入CFR1寄存器地址
	for(j=0;j<4;j++)
	{
		Write_8bit(CFR1[j]);
	}
	AD9910_CSN_Set;	
	delay_us (10);
	
	AD9910_CSN_Clr;
	Write_8bit(0x01);																// 将单频模式的CFR2[]写入CFR2寄存器地址
	for(j=0;j<4;j++)
	{
		Write_8bit(CFR2[j]);
	}
	AD9910_CSN_Set;	
	delay_us (10);
	
	
	AD9910_IUP_Clr;																	// 更新AD9910输出
	delay_us (10);
	AD9910_IUP_Set;
	delay_us (10);
	AD9910_IUP_Clr;
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void AD9910_Parallel_Profile_Init(void)
//函数功能:AD9910单频Profile初始化
//入口参数:无
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void AD9910_Parallel_Profile_Init(void)
{
	int j;
	
	u8 CFR1[]={0x00,0x40,0x00,0x00};								// 开启AD9910反Sinc滤波器					                              
	u8 CFR2[]={0x01,0x40,0x08,0x30};								// 使能单频Profiles调制幅度 （SYNC_CLK使能	PDCLK使能		同步时序验证禁用——这些是默认的）
	
	AD9910_CSN_Clr;
	Write_8bit(0x00);																// 将单频模式的CFR1[]写入CFR1寄存器地址
	for(j=0;j<4;j++)
	{
		Write_8bit(CFR1[j]);
	}
	AD9910_CSN_Set;	
	delay_us (10);
	
	AD9910_CSN_Clr;
	Write_8bit(0x01);																// 将单频模式的CFR2[]写入CFR2寄存器地址
	for(j=0;j<4;j++)
	{
		Write_8bit(CFR2[j]);
	}
	AD9910_CSN_Set;	
	delay_us (10);
	
	
	AD9910_IUP_Clr;																	// 更新AD9910输出
	delay_us (10);
	AD9910_IUP_Set;
	delay_us (10);
	AD9910_IUP_Clr;
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void AD9910_Parallel_Profile_Set(u8 addr,u32 Freq,u16 Amp ,u16 Pha)
//函数功能:AD9910单频Profile通道、频率、幅度、相位设置
//入口参数:		addr							Profile通道的选择								(0--7)					总共有8个Profile
//						Freq							单频中的频率的设置					 (1Hz--450MHz)
//						Amp								单频中的幅度设置						 (0x0000--0x3FFF)   
//						Pha								单频中的相位设置							(0--360°)
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void AD9910_Parallel_Profile_Set()
{
	
}
//---------------------------------------------------------------------------------------------------------------------------------
//函数名称:void AD9910_Singal_Profile_Set(u8 addr,u32 Freq,u16 Amp ,u16 Pha)
//函数功能:AD9910单频Profile通道、频率、幅度、相位设置
//入口参数:		addr							Profile通道的选择								(0--7)					总共有8个Profile
//						Freq							单频中的频率的设置					 (1Hz--450MHz)
//						Amp								单频中的幅度设置						 (0x0000--0x3FFF)   
//						Pha								单频中的相位设置							(0--360°)
//出口参数:无
//---------------------------------------------------------------------------------------------------------------------------------
void AD9910_Singal_Profile_Set(u8 addr,u32 Freq,u16 Amp ,u16 Pha)
{
	  u32 Temp_Fre,Temp_Amp,Temp_Pha; 
		u8  Temp_addr;
		int k;
	  Temp_Fre=(u32)Freq*4.294967296;											// 频率对应上频率的FTW		4.294967296=(2^32)/1000000000		设置的范围是（1Hz~450MHz）
		Temp_Pha=(u16)Pha*182.044444444;										// 相位对应上相位的POW		182.044444444=2^16/360					设置的范围是（0~360°）
		Temp_Amp=Amp;																				// 因为幅度无法准确的对应上  	所以没有转换 								设置的范围是（0x0000~0x3FFF）
	
		switch(addr)																				// 选择要写入的通道（通道0~7）
		{
			case 0 :	Temp_addr=0x0e;break;
			case 1 :	Temp_addr=0x0f;break;
			case 2 :	Temp_addr=0x10;break;
			case 3 :	Temp_addr=0x11;break;
			case 4 :	Temp_addr=0x12;break;
			case 5 :	Temp_addr=0x13;break;
			case 6 :	Temp_addr=0x14;break;
			case 7 :	Temp_addr=0x15;break;
			default:break;
		}
		
		Profile_All[7]=(u8)Temp_Fre;												// 将频率幅度相位的值存入暂存地址——Profile_All
	    Profile_All[6]=(u8)(Temp_Fre>>8);
		Profile_All[5]=(u8)(Temp_Fre>>16);
	    Profile_All[4]=(u8)(Temp_Fre>>24);
		Profile_All[3]=(u8)Temp_Pha;
		Profile_All[2]=(u8)(Temp_Pha>>8);
		Profile_All[1]=(u8)Temp_Amp;
		Profile_All[0]=(u8)(Temp_Amp>>8);	
		
		AD9910_CSN_Clr;
		Write_8bit(Temp_addr);															// 将暂存地址的值写入 Profile地址
		for(k=0;k<8;k++)
		{
			Write_8bit(Profile_All[k]);
		}
		AD9910_CSN_Set;																			// 更新AD9910输出
		
		delay_us (10);
		AD9910_IUP_Set;
		delay_us (10);
		AD9910_IUP_Clr;
}

/* Main ---------------------------------------------- */
