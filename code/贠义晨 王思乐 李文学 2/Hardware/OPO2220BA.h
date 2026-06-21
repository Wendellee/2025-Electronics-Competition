#ifndef __OPO2220BA_H
#define __OPO2220BA_H
#ifdef AD5272_GLOBALS
   #define AD5272_EXT
#else
   #define AD5272_EXT extern
#endif // AD5272_GLOBALS
//------------------------------------------------------------------------------
//==============================================================================
#define AD5272_ADD_WRITE        0x5e        // ADDR: 0:0x5e; 1:0x58; NC:0x5c
#define AD5272_ADD_READ         (AD5272_ADD_WRITE + 1)        //       0:0x5f; 1:0x59; NC:0x5d

//------------------------------------------------------------------------------

void AD5272Init(void);
   
void AD5272Init1(void);

//------------------------------------------------------------------------------
#define AD5272_CMD_NOP          0x0         // NOP 
#define AD5272_CMD_WRITE_RDAC   0x1         // Write contents of serial register data to RDAC
#define AD5272_CMD_READ_RDAC    0x2         // Read contents of RDAC wiper register
#define AD5272_CMD_STORE_RDAC   0x3         // Store wiper setting:Store RDAC setting to 50-TP
#define AD5272_CMD_RESET        0x4         // Software resiter: Refresh RDAC with last 50-TP stored value
#define AD5272_CMD_READ_50TP    0x5         // Read contents of 50-TP from SDO output in the next frame
#define AD5272_CMD_READ_ADD     0x6         // Read address of the last 50-TP
#define AD5272_CMD_WRITE_CNTR   0x7         // Write the contents of the serial register data to control register
#define AD5272_CMD_READ_CNTR    0x8         // Read the contents of the control register
#define AD5272_CMD_SHUTDOWN     0x9         // Software shutdown; D0=0:Normal mode, 1: shutdown mode

//------------------------------------------------------------------------------
unsigned char AD5272WriteByte(unsigned char * pucByte);
unsigned char AD5272ReadByte(unsigned char * pucByte);

unsigned char AD5272WriteCmd(unsigned char ucCmd, unsigned int nData);
unsigned int AD5272ReadInt16(void);
//------------------
unsigned char AD5272WriteByte1(unsigned char * pucByte);
unsigned char AD5272ReadByte1(unsigned char * pucByte);

unsigned char AD5272WriteCmd1(unsigned char ucCmd, unsigned int nData);
unsigned int AD5272ReadInt161(void);

//------------------------------------------------------------------------------
#define AD5272_ENABLE_UPDATE    AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x2)
#define AD5272_DISABLE_UPDATE   AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x0)
#define AD5272_ENABLE_50TP      AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x3)
#define AD5272_DISABLE_50TP     AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x2)

#define AD5272_RESET            AD5272WriteCmd(AD5272_CMD_RESET, 0x0)

#define AD5272_WRITE_RDAC(x)    AD5272WriteCmd(ADC5272_CMD_WRITE_RDAC, x)
#define AD5272_STORE_RDAC(x)    AD5272WriteCmd(ADC5272_CMD_STORE_RDAC, x)
//------------
#define AD5272_ENABLE_UPDATE1    AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x2)
#define AD5272_DISABLE_UPDATE1   AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x0)
#define AD5272_ENABLE_50TP1      AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x3)
#define AD5272_DISABLE_50TP1     AD5272WriteCmd(AD5272_CMD_WRITE_CNTR, 0x2)

#define AD5272_RESET1            AD5272WriteCmd(AD5272_CMD_RESET, 0x0)

#define AD5272_WRITE_RDAC1(x)    AD5272WriteCmd(ADC5272_CMD_WRITE_RDAC, x)
#define AD5272_STORE_RDAC1(x)    AD5272WriteCmd(ADC5272_CMD_STORE_RDAC, x)
//-----------------------------------------------------------------------------------------
void AD5272WriteRDAC(unsigned int nRDAC);
unsigned int AD5272ReadRDAC(void);

unsigned int AD5272Read50TP(void);
unsigned int AD5272Read50TPAddress(void);
void AD5272Store50TP(void);
//--------------
void AD5272WriteRDAC1(unsigned int nRDAC);
unsigned int AD5272ReadRDAC1(void);

unsigned int AD5272Read50TP1(void);
unsigned int AD5272Read50TPAddress1(void);
void AD5272Store50TP1(void);


#endif