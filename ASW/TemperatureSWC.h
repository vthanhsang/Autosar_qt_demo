#ifndef TEMPERATURESWC_H
#define TEMPERATURESWC_H

#include <QObject>
#include <QTimer>

/*
 * ASW Layer - TemperatureSWC (Software Component)
 * ------------------------------------------------------------
 * QUY TAC VANG cua AUTOSAR: SWC nay KHONG include bat ky file nao
 * tu ECUAbstraction hay MCAL. No CHI duoc phep goi API cua RTE.
 *
 * Trach nhiem: doc gia tri tu "cam bien" (thuc te thong qua
 * ECU Abstraction, nhung SWC khong biet dieu do) va ghi vao RTE
 * theo chu ky (runnable dinh ky, mo phong bang QTimer).
 *
 * Trong GUI demo nay, gia tri nhiet do duoc nguoi dung dieu khien
 * bang QSlider -> ham SetSimulatedRawAdc() ghi vao AdcDriver (MCAL)
 * o tang thap nhat, sau do runnable cua SWC nay doc lai qua
 * ECU Abstraction va day vao RTE - dung 100% theo flow ASW->RTE.
 */

class TemperatureSWC : public QObject
{
    Q_OBJECT

public:
    explicit TemperatureSWC(QObject* parent = nullptr);

    // Khoi dong runnable theo chu ky (giong nhu OS Task trong AUTOSAR)
    void Start(int periodMs = 200);

public slots:
    // Runnable_TemperatureSWC_ReadAndSend
    // Day la "runnable" duoc OS/Scheduler goi dinh ky.
    void Runnable_ReadAndSend();

private:
    QTimer m_periodicTimer;
};

#endif // TEMPERATURESWC_H
