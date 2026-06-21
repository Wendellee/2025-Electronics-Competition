#ifndef __TIMER_H
#define __TIMER_H

void Timer_Init(u32 psc, u32 arr);
void GPIO_init();
void EXTIX_Init(void);
#define PerpheralBit(_ADDR,_Bit) *(unsigned long*)(0x42000000+((unsigned long)&(_ADDR)-0x40000000)*32 + _Bit*4)

#define PA0        PerpheralBit(GPIOA->ODR,0)
#define PA1        PerpheralBit(GPIOA->ODR,1)
#define PA2        PerpheralBit(GPIOA->ODR,2)
#endif
