#include "potentiometer.h"

uint32_t horizontal, vertical;


static uint32_t adc_read_channel(uint32_t channel)
{
    ADC_ChannelConfTypeDef sConfig = {0};				//定义一个配置结构体
    uint32_t value = 0;

    sConfig.Channel = channel;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) return 0;

    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        value = HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);				//读完停止防止下一次读取干扰
    return value;
}

void potentiometer_value(void)
{
    static uint8_t reconfigured = 0;

    if (!reconfigured)
    {
        hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;			//关闭扫描模式
        hadc1.Init.NbrOfConversion = 1;									//只读取一个通道
        HAL_ADC_Init(&hadc1);
        reconfigured = 1;
    }

    horizontal = adc_read_channel(ADC_CHANNEL_1);
    vertical   = adc_read_channel(ADC_CHANNEL_2);

    Angle_result.roll  = (float)horizontal * 180.0f / 4095.0f;
    Angle_result.pitch = (float)vertical   * 180.0f / 4095.0f;
}
