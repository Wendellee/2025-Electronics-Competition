///* Introduce ----------------------------------------- *
//	
// ----------------------------------------------------- */
///* Include ------------------------------------------- */
//#include "APP_LWX_DAC.h"
///* User Temp Include --------------------------------- */
///* LWX BSP Driver Lib -------------------------------- */
///* User Define --------------------------------------- */
///* User Variable ------------------------------------- */
///* User Extern --------------------------------------- */
//UserWave_InitTypeDef UserWave_Config(uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase)
//{
//	UserWave_InitTypeDef UserWave_StructureInit;
//	UserWave_StructureInit.Ampl = ampl;
//	UserWave_StructureInit.Offset = offset;
//	UserWave_StructureInit.Freq = freq;
//	UserWave_StructureInit.Duty = duty;
//	UserWave_StructureInit.Phase = phase;
//	return UserWave_StructureInit;
//}

//UserDAC_InitTypeDef UserDAC_Config(UserDACx_ConfigTypeDef userDACx,UserWave_Type wave_Type)
//{
//	UserDAC_InitTypeDef UserDAC_StructureInit;
//	UserDAC_StructureInit.UserDACx = userDACx;
//	UserDAC_StructureInit.Wave_Type = wave_Type; 
//	return UserDAC_StructureInit;
//}/* User Function ------------------------------------- */

///* Main ---------------------------------------------- */
//void UserDAC_Init(UserDAC_InitTypeDef *UserDAC,uint16_t *Input)
//{
//	BSP_DAC_GPIO_Init();
//	if(UserDAC->UserDACx == User_SelectDAC1)
//	{
//		if(UserDAC->Wave_Type == UserWave_Dc)
//		{
//			DC1_Init();
//		}else{
//			BSP_DAC_TIM7_Init(30000);
//			BSP_DAC1_Init();
//			BSP_DAC1_DMA_Init(30000,Input);
//		}
//	}else if(UserDAC->UserDACx == User_SelectDAC2)
//	{
//		if(UserDAC->Wave_Type == UserWave_Dc)
//		{
//			DC2_Init();
//		}else{
//			BSP_DAC_TIM7_Init(30000);
//			BSP_DAC2_Init();
//			BSP_DAC2_DMA_Init(30000,Input);
//		}
//	}
////	printf("%d,%d,%d,%d,%d\n",UserDAC->UserWave.Ampl,UserDAC->UserWave.Offset,UserDAC->UserWave.Freq,UserDAC->UserWave.Duty,UserDAC->UserWave.Phase);                             
////	printf("UserDACx = %d\n",UserDAC->UserDACx);
////	printf("Wave_Type = %d\n",UserDAC->Wave_Type);
//}

//void UserDAC_Set(UserDAC_InitTypeDef *UserDAC,UserWave_InitTypeDef *UserWave,uint16_t *Input)
//{
//	if(UserDAC->Wave_Type == UserWave_Sin)
//	{
//		Wave_Sin(Input,30000,UserWave->Ampl,UserWave->Offset,UserWave->Freq,UserWave->Duty,UserWave->Phase);
//	}else if(UserDAC->Wave_Type == UserWave_Squ)
//	{
//		Wave_Squ(Input,30000,UserWave->Ampl,UserWave->Offset,UserWave->Freq,UserWave->Duty,UserWave->Phase);
//	}else if(UserDAC->Wave_Type == UserWave_Tri)
//	{
//		Wave_Tri(Input,30000,UserWave->Ampl,UserWave->Offset,UserWave->Freq,UserWave->Duty,UserWave->Phase);
//	}
//}



