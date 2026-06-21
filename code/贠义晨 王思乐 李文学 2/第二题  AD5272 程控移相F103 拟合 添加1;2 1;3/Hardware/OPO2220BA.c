#include "IIC_SCCB.h"
#include "Delay.h"
#include "OPO2220BA.h" 
//#include "usart.h" 
#define AD5272_GLOBALS        1              // Define the global variables

#include "Delay.h"

unsigned int AD5272_Dz;
unsigned int AD5272_Dz1;

//------------------------------------------------------------------------------
void AD5272Init(void) {
    AD5272_ENABLE_UPDATE;    
}

//------------------------------------------------------------------------------
unsigned char test_addr = 0;
unsigned char AD5272WriteByte(unsigned char * pucByte) {
    IIC_Start();
    ;
    if(IIC_SendByte(AD5272_ADD_WRITE)) return 1;
    ;
    if(IIC_SendByte(*(pucByte ++))) return 2;
    ;
    if(IIC_SendByte(*(pucByte))) return 3;

//    IIC_SendByte(AD5272_ADD_WRITE);
//    IIC_SendByte(*(pucByte ++));
//    IIC_SendByte(*(pucByte));
    IIC_Stop();
    return 0;

    return SCCB_Write_Char(AD5272_ADD_WRITE, *pucByte, *(pucByte + 1));;
    
}

//------------------------------------------------------------------------------
unsigned char AD5272ReadByte(unsigned char * pucByte) {
    IIC_Start();
    ;
    if(IIC_SendByte(AD5272_ADD_READ)) return 1;
    
    *(pucByte ++) = SCCB_RD_Byte();
    SCCB_Ack();
    *(pucByte) = SCCB_RD_Byte();
    SCCB_No_Ack();
    IIC_Stop();
    return 0;    
}

//------------------------------------------------------------------------------
unsigned char AD5272WriteCmd(unsigned char ucCmd, unsigned int nData) {
    unsigned char ucData[2];
    
    ucData[0] = (unsigned char)((ucCmd << 2) | (nData >> 8));
    ucData[1] = (unsigned char)(nData & 0xff);
    
    return AD5272WriteByte(ucData);
}

unsigned int AD5272ReadInt16(void) {
    unsigned char ucData[2];
    unsigned int nNumber;
    
    AD5272ReadByte(ucData);
    nNumber = ucData[0] & 0x3;
    nNumber = (nNumber << 8) + ucData[1];
    return nNumber;
    
}

//------------------------------------------------------------------------------
void AD5272WriteRDAC(unsigned int nRDAC) {
    AD5272WriteCmd(AD5272_CMD_WRITE_RDAC, nRDAC);
}

unsigned int AD5272ReadRDAC(void) {
    AD5272WriteCmd(AD5272_CMD_READ_RDAC, 0x0);
    return AD5272ReadInt16();
}


//------------------------------------------------------------------------------
unsigned int AD5272Read50TP(void) {
    AD5272WriteCmd(AD5272_CMD_READ_RDAC, 0x0);
    return AD5272ReadInt16();
}

unsigned int AD5272Read50TPAddress(void) {
    AD5272WriteCmd(AD5272_CMD_READ_ADD, 0x0);
    return AD5272ReadInt16();
}

void AD5272Store50TOP(void) {
        AD5272_ENABLE_50TP;
        AD5272WriteCmd(AD5272_CMD_STORE_RDAC, 0x0);    
        AD5272_DISABLE_50TP;        
}
/* AD5272_B -----------------------------------------------*/
//AD5272_B

void AD5272Init1(void) {
    AD5272_ENABLE_UPDATE1;    
}


//------------------------------------------------------------------------------
//unsigned char test_addr = 0;
unsigned char AD5272WriteByte1(unsigned char * pucByte) {
    IIC_Start1();
    ;
    if(IIC_SendByte1(AD5272_ADD_WRITE)) return 1;
    ;
    if(IIC_SendByte1(*(pucByte ++))) return 2;
    ;
    if(IIC_SendByte1(*(pucByte))) return 3;

//    IIC_SendByte(AD5272_ADD_WRITE);
//    IIC_SendByte(*(pucByte ++));
//    IIC_SendByte(*(pucByte));
    IIC_Stop1();
    return 0;

    return SCCB_Write_Char1(AD5272_ADD_WRITE, *pucByte, *(pucByte + 1));;
    
}

//------------------------------------------------------------------------------
unsigned char AD5272ReadByte1(unsigned char * pucByte) {
    IIC_Start1();
    ;
    if(IIC_SendByte1(AD5272_ADD_READ)) return 1;
    
    *(pucByte ++) = SCCB_RD_Byte1();
    SCCB_Ack1();
    *(pucByte) = SCCB_RD_Byte1();
    SCCB_No_Ack1();
    IIC_Stop1();
    return 0;    
}

//------------------------------------------------------------------------------
unsigned char AD5272WriteCmd1(unsigned char ucCmd, unsigned int nData) {
    unsigned char ucData[2];
    
    ucData[0] = (unsigned char)((ucCmd << 2) | (nData >> 8));
    ucData[1] = (unsigned char)(nData & 0xff);
    
    return AD5272WriteByte1(ucData);
}

unsigned int AD5272ReadInt161(void) {
    unsigned char ucData[2];
    unsigned int nNumber;
    
    AD5272ReadByte1(ucData);
    nNumber = ucData[0] & 0x3;
    nNumber = (nNumber << 8) + ucData[1];
    return nNumber;
    
}

//------------------------------------------------------------------------------
void AD5272WriteRDAC1(unsigned int nRDAC) {
    AD5272WriteCmd1(AD5272_CMD_WRITE_RDAC, nRDAC);
}

unsigned int AD5272ReadRDAC1(void) {
    AD5272WriteCmd1(AD5272_CMD_READ_RDAC, 0x0);
    return AD5272ReadInt161();
}


//------------------------------------------------------------------------------
unsigned int AD5272Read50TP1(void) {
    AD5272WriteCmd1(AD5272_CMD_READ_RDAC, 0x0);
    return AD5272ReadInt161();
}

unsigned int AD5272Read50TPAddress1(void) {
    AD5272WriteCmd1(AD5272_CMD_READ_ADD, 0x0);
    return AD5272ReadInt161();
}

void AD5272Store50TOP1(void) {
        AD5272_ENABLE_50TP1;
        AD5272WriteCmd1(AD5272_CMD_STORE_RDAC, 0x0);    
        AD5272_DISABLE_50TP1;        
}

//void MAIN_Initialize_from_Saved_Settings( void ) 
//{ 
//    IIC_GPIO_Init();
//    AD5272Init();
//    AD5272WriteRDAC(11);
//    unsigned char start[] = {0x07 << 2, 0x02};
//    AD5272WriteByte(start);
//    start[1] = AD5272_CMD_READ_CNTR << 2;
//    start[0] = 0xff;
//    int i = 1; 
//	while (1)
//	{
//		i++;
//        
////        if(AD5272_ENABLE_UPDATE == 0) {
////            while(1) {
////                AD5272_ENABLE_UPDATE;
////            }
////        } else {
////            test_addr = (test_addr + 1) % 128;
////        }
//		Delay_ms(10);
//		AD5272_ENABLE_UPDATE;
//		Delay_ms(10);
//		AD5272WriteRDAC(i);
//		
//		AD5272_Dz = AD5272ReadRDAC();
////        AD5272WriteCmd(AD5272_CMD_READ_CNTR, 0x0);
////        
//		printf("%d\r\n", AD5272_Dz);
//		Delay_ms(100);
//	}
//}

