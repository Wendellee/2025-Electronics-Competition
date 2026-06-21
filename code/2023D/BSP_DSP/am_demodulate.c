/*include */
#include "am_demodulate.h"

// Function definitions go here


// 全局结构体实例
EnvelopeDetector envDet;

// 初始化包络检测器
void EnvDetector_Init(void) 
{
    envDet.sum = 0.0f;
    envDet.index = 0;
    for(int i=0; i<WINDOW_SIZE; i++) {
        envDet.window[i] = 0.0f;
    }
}

// 包络提取函数 (实时处理单个采样点)
float EnvDetector_Process(float sample)
{
    // 移除旧值
    float old_val = envDet.window[envDet.index];
    envDet.sum -= old_val;
    
    // 计算新值的平方
    float sq_val = sample * sample;
    
    // 更新环形缓冲区
    envDet.window[envDet.index] = sq_val;
    envDet.sum += sq_val;
    
    // 更新索引
    envDet.index = (envDet.index + 1) % WINDOW_SIZE;
    
    // 计算平均值并取平方根 (包络)
    float avg = envDet.sum / WINDOW_SIZE;
    return sqrtf(avg);
}

// 计算调幅系数 (非实时，处理完整包络数组)
float CalculateModulationIndex(uint16_t* envelope, uint16_t len)
 {
    // 找包络的最大最小值 (跳过前几个点避免不稳定)
    float max = envelope[WINDOW_SIZE];
    float min = envelope[WINDOW_SIZE];
    
    for(uint16_t i=WINDOW_SIZE; i<len; i++) {
        if(envelope[i] > max) max = envelope[i];
        if(envelope[i] < min) min = envelope[i];
    }
    
    // 计算调制系数 ma = (A_max - A_min) / (A_max + A_min)
    return (max - min) / (max + min);
}



// // 主处理函数 (在ADC采集完成后调用)
// void ProcessAMSignal(void) 
// {
//     // 1. 转换ADC值为电压 (假设参考电压3.3V)
//     for(int i=0; i<BUFFER_SIZE; i++) {
//         float voltage = (float)adcBuffer[i] * 3.3f / 4095.0f;
        
//         // 去除直流偏移（根据图片有绿色基线，假设是Vref/2）
//         voltage -= 1.65f;  // 3.3V/2 = 1.65V
        
//         // 2. 提取包络
//         envelopeBuffer[i] = EnvDetector_Process(voltage);
//     }
    
//     // 3. 计算调幅系数
//     float ma = CalculateModulationIndex(envelopeBuffer, BUFFER_SIZE);
    
//     // 可在此发送ma到串口或显示
// }