#ifndef FANCONTROLSWC_H
#define FANCONTROLSWC_H

#include <QObject>
#include <QTimer>

/*
 * ASW Layer - FanControlSWC (Software Component)
 * ------------------------------------------------------------
 * Day la SWC "chuan" nhat trong demo: nguyen ham nay CHI lam viec
 * voi RTE, khong include bat ky thu gi tu ECUAbstraction/MCAL.
 *
 * Logic nghiep vu (business logic) nam o day:
 *   - Doc nhiet do qua Rte_Read_PT_Temperature_value()
 *   - Neu nhiet do > nguong -> bat quat
 *   - Ghi quyet dinh qua Rte_Write_PT_FanCmd_state()
 *
 * Day chinh la gia tri cua kien truc layer: logic nghiep vu hoan
 * toan doc lap phan cung, co the porting sang ECU khac ma khong
 * sua 1 dong code nao trong file nay.
 */

class FanControlSWC : public QObject
{
    Q_OBJECT

public:
    explicit FanControlSWC(QObject* parent = nullptr);

    void Start(int periodMs = 200);

    // Cho phep GUI / nguoi dung chinh nguong bat quat (tinh nang demo)
    void SetThreshold(float thresholdCelsius);

public slots:
    // Runnable_FanControlSWC_DecideAndActuate
    void Runnable_DecideAndActuate();

private:
    QTimer m_periodicTimer;
    float  m_thresholdCelsius = 40.0f; // nguong bat quat: 40 do C
};

#endif // FANCONTROLSWC_H
