#include "TemperatureSensor.h"

TemperatureSensor& TemperatureSensor::getInstance()
{
    static TemperatureSensor instance;
    return instance;
}

Std_ReturnType TemperatureSensor::ReadTemperature(float* temperatureCelsius)
{
    if (temperatureCelsius == nullptr) {
        return E_NOT_OK;
    }

    Adc_ValueGroupType rawValue = 0;
    Std_ReturnType ret = AdcDriver::getInstance().Adc_ReadGroup(ADC_CHANNEL_TEMP, &rawValue);

    if (ret != E_OK) {
        return E_NOT_OK;
    }

    // Anh xa tuyen tinh: raw [0..4095] -> nhiet do [-20..120] do C
    float ratio = static_cast<float>(rawValue) / ADC_MAX_VALUE;
    *temperatureCelsius = TEMP_MIN_C + ratio * (TEMP_MAX_C - TEMP_MIN_C);

    return E_OK;
}
