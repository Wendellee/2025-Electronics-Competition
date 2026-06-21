#ifndef __AM_DEMODULATE_H
#define __AM_DEMODULATE_H

#include <math.h>
#include "stm32f4xx.h"
// Function declarations and definitions go here

// 配置参数
#define SAMPLE_RATE     500000.0f   // 采样率 (根据实际调整)
#define CARRIER_FREQ    100000.0f    // 载波频率 (根据实际调整)
#define WINDOW_SIZE     3           // 滑动窗口大小 = 采样率/(2*载波频率)
#define BUFFER_SIZE     5000         // 采样缓冲区大小

// 包络提取结构体
typedef struct {
    float window[WINDOW_SIZE]; // 环形缓冲区
    float sum;                // 当前窗口内平方和
    uint8_t index;            // 环形缓冲区索引
} EnvelopeDetector;

// 全局结构体实例
extern EnvelopeDetector envDet;

void EnvDetector_Init(void);
float EnvDetector_Process(float sample);
float CalculateModulationIndex(uint16_t* envelope, uint16_t len);
// void ProcessAMSignal(void);

#endif // AM_DEMODULATE_H