#include "Rte.h"

Rte::Rte(QObject* parent)
    : QObject(parent)
    , m_vsaTemperature(25.0f)
    , m_vsaFanState(FanState::OFF)
{
}

Rte& Rte::getInstance()
{
    static Rte instance;
    return instance;
}

Std_ReturnType Rte::Rte_Write_PT_Temperature_value(float temperature)
{
    m_vsaTemperature = temperature;

    // RTE thong bao cho moi "Receiver Port" da dang ky (o day la GUI)
    emit temperatureUpdated(m_vsaTemperature);

    return E_OK;
}

Std_ReturnType Rte::Rte_Read_PT_Temperature_value(float* temperature) const
{
    if (temperature == nullptr) {
        return E_NOT_OK;
    }
    *temperature = m_vsaTemperature;
    return E_OK;
}

Std_ReturnType Rte::Rte_Call_PT_RawSensor_ReadTemperature(float* temperature) const
{
    // RTE goi xuong ECU Abstraction thay cho SWC. SWC (TemperatureSWC)
    // chi can goi Rte_Call_PT_RawSensor_ReadTemperature(), khong can
    // include hay biet ve TemperatureSensor / AdcDriver ben duoi.
    return TemperatureSensor::getInstance().ReadTemperature(temperature);
}

Std_ReturnType Rte::Rte_Write_PT_FanCmd_state(FanState state)
{
    m_vsaFanState = state;

    // RTE chuyen tiep quyet dinh xuong ECU Abstraction (FanDriver),
    // roi FanDriver moi goi xuong MCAL (DioDriver). Day la luong
    // RTE -> ECU Abstraction -> MCAL dung chieu kien truc AUTOSAR.
    FanDriver::getInstance().SetFanState(state);

    emit fanStateUpdated(m_vsaFanState);
    return E_OK;
}

Std_ReturnType Rte::Rte_Read_PT_FanCmd_state(FanState* state) const
{
    if (state == nullptr) {
        return E_NOT_OK;
    }
    *state = m_vsaFanState;
    return E_OK;
}
