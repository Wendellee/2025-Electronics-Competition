#ifndef __IIC_SCCB_H
#define __IIC_SCCB_H
#define GPIO_SCL GPIO_Pin_6
#define GPIO_SDA GPIO_Pin_7

#define GPIO_SCL1 GPIO_Pin_6
#define GPIO_SDA1 GPIO_Pin_7

#define uint8_t unsigned char
#define uint16_t unsigned short

#define BITBAND(addr, bitnum) ((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) 
#define MEM_ADDR(addr)  *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)   MEM_ADDR(BITBAND(addr, bitnum)) 
//IO口地址映射
#define GPIOA_ODR_Addr    (GPIOA_BASE+12) //0x4001080C 
#define GPIOB_ODR_Addr    (GPIOB_BASE+12) //0x40010C0C 
#define GPIOC_ODR_Addr    (GPIOC_BASE+12) //0x4001100C 
#define GPIOD_ODR_Addr    (GPIOD_BASE+12) //0x4001140C 
#define GPIOE_ODR_Addr    (GPIOE_BASE+12) //0x4001180C 
#define GPIOF_ODR_Addr    (GPIOF_BASE+12) //0x40011A0C    
#define GPIOG_ODR_Addr    (GPIOG_BASE+12) //0x40011E0C    

#define GPIOA_IDR_Addr    (GPIOA_BASE+8) //0x40010808 
#define GPIOB_IDR_Addr    (GPIOB_BASE+8) //0x40010C08 
#define GPIOC_IDR_Addr    (GPIOC_BASE+8) //0x40011008 
#define GPIOD_IDR_Addr    (GPIOD_BASE+8) //0x40011408 
#define GPIOE_IDR_Addr    (GPIOE_BASE+8) //0x40011808 
#define GPIOF_IDR_Addr    (GPIOF_BASE+8) //0x40011A08 
#define GPIOG_IDR_Addr    (GPIOG_BASE+8) //0x40011E08 
 
//IO口操作,只对单一的IO口!
//确保n的值小于16!
#define PAout(n)   BIT_ADDR(GPIOA_ODR_Addr,n)  //输出 
#define PAin(n)    BIT_ADDR(GPIOA_IDR_Addr,n)  //输入 

#define PBout(n)   BIT_ADDR(GPIOB_ODR_Addr,n)  //输出 
#define PBin(n)    BIT_ADDR(GPIOB_IDR_Addr,n)  //输入 

#define PCout(n)   BIT_ADDR(GPIOC_ODR_Addr,n)  //输出 
#define PCin(n)    BIT_ADDR(GPIOC_IDR_Addr,n)  //输入 

#define PDout(n)   BIT_ADDR(GPIOD_ODR_Addr,n)  //输出 
#define PDin(n)    BIT_ADDR(GPIOD_IDR_Addr,n)  //输入 

#define PEout(n)   BIT_ADDR(GPIOE_ODR_Addr,n)  //输出 
#define PEin(n)    BIT_ADDR(GPIOE_IDR_Addr,n)  //输入

#define PFout(n)   BIT_ADDR(GPIOF_ODR_Addr,n)  //输出 
#define PFin(n)    BIT_ADDR(GPIOF_IDR_Addr,n)  //输入

#define PGout(n)   BIT_ADDR(GPIOG_ODR_Addr,n)  //输出 
#define PGin(n)    BIT_ADDR(GPIOG_IDR_Addr,n)  //输入




void IIC_GPIO_Init(void);
char SCCB_Read_Char(uint8_t ID, uint16_t address) ;
char SCCB_Write_Char(uint8_t ID, uint8_t address, uint8_t Data);
void SCCB_Burst_Read_Char(uint8_t ID, uint16_t address, uint8_t *Data, uint8_t size);
void SCCB_Burst_Write_Char(uint8_t ID, uint16_t address, uint8_t *Data, uint8_t size);
void IIC_Start(void);
void IIC_Stop(void);
uint8_t IIC_SendByte(uint8_t Byte);
uint8_t SCCB_RD_Byte(void);
void SCCB_No_Ack(void);
void SCCB_Ack(void);

void IIC_GPIO_Init1(void);
char SCCB_Read_Char1(uint8_t ID, uint16_t address) ;
char SCCB_Write_Char1(uint8_t ID, uint8_t address, uint8_t Data);
void SCCB_Burst_Read_Char1(uint8_t ID, uint16_t address, uint8_t *Data, uint8_t size);
void SCCB_Burst_Write_Char1(uint8_t ID, uint16_t address, uint8_t *Data, uint8_t size);
void IIC_Start1(void);
void IIC_Stop1(void);
uint8_t IIC_SendByte1(uint8_t Byte);
uint8_t SCCB_RD_Byte1(void);
void SCCB_No_Ack1(void);
void SCCB_Ack1(void);
#endif