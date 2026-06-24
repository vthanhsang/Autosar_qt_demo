#include "TemperatureSWC.h"
#include "../RTE/Rte.h"

TemperatureSWC::TemperatureSWC(QObject* parent)
    : QObject(parent)
{
    connect(&m_periodicTimer, &QTimer::timeout, this, &TemperatureSWC::Runnable_ReadAndSend);
}

void TemperatureSWC::Start(int periodMs)
{
    m_periodicTimer.start(periodMs);
}

void TemperatureSWC::Runnable_ReadAndSend()
{
    float temperature = 25.0f;

    // SWC nay CHI goi RTE. Khong include ECUAbstraction, khong include
    // MCAL. RTE se tu lo viec lay gia tri tu lop duoi (xem
    // Rte::Rte_Call_PT_RawSensor_ReadTemperature trong Rte.cpp).
    Std_ReturnType ret = Rte::getInstance().Rte_Call_PT_RawSensor_ReadTemperature(&temperature);

    if (ret == E_OK) {
        Rte::getInstance().Rte_Write_PT_Temperature_value(temperature);
    }
}
