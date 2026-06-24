#include "AdcDriver.h"

AdcDriver& AdcDriver::getInstance()
{
    static AdcDriver instance;
    return instance;
}

Std_ReturnType AdcDriver::Adc_ReadGroup(uint8_t channelId, Adc_ValueGroupType* value)
{
    if (value == nullptr || channelId >= 4) {
        return E_NOT_OK;
    }

    *value = m_channelValue[channelId];
    return E_OK;
}

void AdcDriver::Sim_SetRawValue(uint8_t channelId, Adc_ValueGroupType rawValue)
{
    if (channelId < 4) {
        m_channelValue[channelId] = rawValue;
    }
}
