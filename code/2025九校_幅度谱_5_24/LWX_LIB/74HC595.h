#ifndef __74HC595_H__
#define __74HC595_H__
 
 
 
 //SCLK£¨SHCP£©
 
#define SHCP_GPIO_PORT      GPIOC			              
#define SHCP_GPIO_CLK 	    RCC_AHB1Periph_GPIOC		
#define SHCP_GPIO_PIN	    GPIO_Pin_6		   

 //RCLK£¨STCP£©
#define STCP_GPIO_PORT      GPIOC		              
#define STCP_GPIO_CLK 	    RCC_AHB1Periph_GPIOC		
#define STCP_GPIO_PIN	    GPIO_Pin_7		        
 
#define DS_GPIO_PORT        GPIOC			              
#define DS_GPIO_CLK 	    RCC_AHB1Periph_GPIOC		
#define DS_GPIO_PIN	        GPIO_Pin_9	
 
#define HC595_SHCP_Low()      GPIO_ResetBits( SHCP_GPIO_PORT, SHCP_GPIO_PIN )
#define HC595_SHCP_High()     GPIO_SetBits( SHCP_GPIO_PORT, SHCP_GPIO_PIN )
#define HC595_STCP_Low()      GPIO_ResetBits( STCP_GPIO_PORT, STCP_GPIO_PIN )
#define HC595_STCP_High()     GPIO_SetBits( STCP_GPIO_PORT, STCP_GPIO_PIN )
#define HC595_Data_Low()      GPIO_ResetBits( DS_GPIO_PORT, DS_GPIO_PIN )
#define HC595_Data_High()     GPIO_SetBits( DS_GPIO_PORT, DS_GPIO_PIN )
 
 
 
void HC595_GPIO_Config(void);
void HC595_Send_Byte(u8 byte);
void HC595_CS(void);
void HC595_Send_Multi_Byte(u8 *data, u16 len);
void calculate_Resistance(uint32_t Resistance); 
 
#endif



