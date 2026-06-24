#include "FanControlSWC.h"
#include "../RTE/Rte.h"

FanControlSWC::FanControlSWC(QObject* parent)
    : QObject(parent)
{
    connect(&m_periodicTimer, &QTimer::timeout, this, &FanControlSWC::Runnable_DecideAndActuate);
}

void FanControlSWC::Start(int periodMs)
{
    m_periodicTimer.start(periodMs);
}

void FanControlSWC::SetThreshold(float thresholdCelsius)
{
    m_thresholdCelsius = thresholdCelsius;
}

void FanControlSWC::Runnable_DecideAndActuate()
{
    float temperature = 0.0f;

    // SWC nay CHI biet RTE. No khong he biet TemperatureSWC ton tai,
    // khong biet co ADC hay cam bien gi ca. Day chinh la decoupling
    // (giai ket noi) ma kien truc AUTOSAR mang lai.
    Std_ReturnType ret = Rte::getInstance().Rte_Read_PT_Temperature_value(&temperature);

    if (ret != E_OK) {
        return;
    }

    FanState decision = (temperature >= m_thresholdCelsius) ? FanState::ON : FanState::OFF;

    // Ghi quyet dinh qua RTE. RTE se tu chuyen tiep xuong ECU Abstraction
    // (FanDriver) -> MCAL (DioDriver). SWC nay khong goi truc tiep
    // FanDriver/DioDriver - dam bao SWC hoan toan doc lap phan cung.
    Rte::getInstance().Rte_Write_PT_FanCmd_state(decision);
}
