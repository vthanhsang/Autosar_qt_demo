#ifndef RTE_H
#define RTE_H

#include <QObject>
#include "../ECUAbstraction/TemperatureSensor.h"
#include "../ECUAbstraction/FanDriver.h"

/*
 * RTE (Runtime Environment)
 * ------------------------------------------------------------
 * Day la lop QUAN TRONG NHAT de hieu AUTOSAR:
 *
 * - SWC KHONG goi truc tiep ham cua SWC khac.
 * - SWC KHONG biet ECU Abstraction / MCAL ton tai.
 * - Moi giao tiep deu di qua RTE thong qua API dang:
 *      Rte_Read_<Port>_<DataElement>(...)
 *      Rte_Write_<Port>_<DataElement>(...)
 *
 * O day:
 *   - TemperatureSWC se goi  Rte_Write_PT_Temperature(value)
 *   - FanControlSWC se goi   Rte_Read_PT_Temperature(&value)
 *
 * RTE dong vai tro "tong dai": nhan du lieu tu SWC nay, luu vao
 * VSA (Variable Service Access / sender-receiver buffer), va cho
 * SWC kia doc ra. RTE cung phat tin hieu Qt (signal) de cap nhat
 * GUI realtime, mo phong co che "notification" cua RTE thuc te.
 */

class Rte : public QObject
{
    Q_OBJECT

public:
    static Rte& getInstance();

    // ----- Port: PT_Temperature (Sender: TemperatureSWC) -----
    Std_ReturnType Rte_Write_PT_Temperature_value(float temperature);
    Std_ReturnType Rte_Read_PT_Temperature_value(float* temperature) const;

    // ----- Client-Server Port: gia lap viec RTE goi xuong ECU Abstraction
    // de lay gia tri cam bien tho, thay vi SWC tu include ECUAbstraction -----
    Std_ReturnType Rte_Call_PT_RawSensor_ReadTemperature(float* temperature) const;

    // ----- Port: PT_FanCmd (Sender: FanControlSWC) -----
    Std_ReturnType Rte_Write_PT_FanCmd_state(FanState state);
    Std_ReturnType Rte_Read_PT_FanCmd_state(FanState* state) const;

signals:
    // Signal noi bo de GUI (MainWindow) cap nhat realtime
    // (trong AUTOSAR thuc, day tuong duong notification cua RTE)
    void temperatureUpdated(float temperature);
    void fanStateUpdated(FanState state);

private:
    explicit Rte(QObject* parent = nullptr);

    float    m_vsaTemperature; // VSA buffer cho tin hieu nhiet do
    FanState m_vsaFanState;    // VSA buffer cho tin hieu trang thai quat
};

#endif // RTE_H
