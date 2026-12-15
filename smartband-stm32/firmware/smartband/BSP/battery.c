#include "battery.h"
#include "delay.h"

void battery_init(void)
{
    GPIO_InitTypeDef gpio;
    ADC_InitTypeDef adc;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);   /* 72MHz / 6 = 12MHz */

    gpio.GPIO_Pin = GPIO_Pin_1;
    gpio.GPIO_Mode = GPIO_Mode_AIN;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);

    adc.ADC_Mode = ADC_Mode_Independent;
    adc.ADC_ScanConvMode = DISABLE;
    adc.ADC_ContinuousConvMode = DISABLE;
    adc.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    adc.ADC_DataAlign = ADC_DataAlign_Right;
    adc.ADC_NbrOfChannel = 1;
    ADC_Init(BATT_ADC, &adc);

    ADC_Cmd(BATT_ADC, ENABLE);

    ADC_ResetCalibration(BATT_ADC);
    while (ADC_GetResetCalibrationStatus(BATT_ADC)) {
    }
    ADC_StartCalibration(BATT_ADC);
    while (ADC_GetCalibrationStatus(BATT_ADC)) {
    }
}

static uint16_t adc_read_once(void)
{
    ADC_RegularChannelConfig(BATT_ADC, BATT_ADC_CHANNEL, 1, ADC_SampleTime_55Cycles5);
    ADC_SoftwareStartConvCmd(BATT_ADC, ENABLE);
    while (!ADC_GetFlagStatus(BATT_ADC, ADC_FLAG_EOC)) {
    }
    return ADC_GetConversionValue(BATT_ADC);
}

uint16_t battery_mv(void)
{
    uint32_t sum = 0;
    uint8_t i;
    uint32_t mv;

    for (i = 0; i < 8; i++) {
        sum += adc_read_once();
    }
    sum /= 8;

    /* 12bit -> 3300mV，再乘分压比 */
    mv = (sum * 3300U) / 4095U;
    mv = (uint32_t)(mv * BATT_DIVIDER);

    return (uint16_t)mv;
}

uint8_t battery_percent(void)
{
    int32_t mv = battery_mv();
    int32_t pct;

    if (mv >= 4200) {
        return 100;
    }
    if (mv <= 3300) {
        return 0;
    }
    pct = (mv - 3300) * 100 / 900;

    return (uint8_t)pct;
}
