//#ifndef __APP_LWX_DAC_H
//#define __APP_LWX_DAC_H
///* Introduce ----------------------------------------- *
//	
// ----------------------------------------------------- */
///* Include ------------------------------------------- */
//#include "stm32f4xx.h"
//#include "BSP_LWX_DC.h"
//#include "BSP_LWX_DDS.h"
///* User Temp Include --------------------------------- */
///* LWX BSP Driver Lib -------------------------------- */
///* User Define --------------------------------------- */
///* User Variable ------------------------------------- */
//typedef enum{
//	User_SelectDAC1 = 1,
//	User_SelectDAC2 = 2	
//}UserDACx_ConfigTypeDef;
//typedef enum{
//	UserWave_Dc = 1,
//	UserWave_Sin = 2,
//	UserWave_Squ = 3,
//	UserWave_Tri = 4,
//	UserWave_Saw = 5
//}UserWave_Type;
//typedef struct{
//	uint32_t Ampl;
//	uint32_t Offset;
//	uint32_t Freq;
//	uint16_t Duty;
//	uint16_t Phase;
//}UserWave_InitTypeDef;
//typedef struct{
//	UserDACx_ConfigTypeDef UserDACx;
//	UserWave_Type Wave_Type;
//}UserDAC_InitTypeDef;


///* User Extern --------------------------------------- */
///* User Function ------------------------------------- */
//UserWave_InitTypeDef UserWave_Config(uint32_t ampl,uint32_t offset,uint32_t freq,uint16_t duty,uint16_t phase);
//UserDAC_InitTypeDef UserDAC_Config(UserDACx_ConfigTypeDef userDACx,UserWave_Type wave_Type);
//void UserDAC_Init(UserDAC_InitTypeDef *UserDAC,uint16_t *Input);
//void UserDAC_Set(UserDAC_InitTypeDef *UserDAC,UserWave_InitTypeDef *UserWave,uint16_t *Input);
///* Main ---------------------------------------------- */






//#endif
