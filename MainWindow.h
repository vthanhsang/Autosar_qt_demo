#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSlider>
#include <QLabel>
#include <QProgressBar>
#include <QFrame>
#include "ASW/TemperatureSWC.h"
#include "ASW/FanControlSWC.h"
#include "MCAL/AdcDriver.h"
#include "ECUAbstraction/FanDriver.h"

/*
 * MainWindow - Dashboard
 * ------------------------------------------------------------
 * Day la lop ben ngoai kien truc AUTOSAR (khong thuoc 4 layer).
 * Vai tro cua MainWindow trong demo nay tuong duong "moi truong
 * mo phong" (Simulation Environment / Test Bench):
 *
 *   1. QSlider dong vai tro "kich thich vat ly" (nguoi dung keo
 *      nhiet do) -> ghi truc tiep vao MCAL (AdcDriver) giong nhu
 *      mot cam bien thuc te dang thay doi gia tri dien ap.
 *   2. Lang nghe signal tu RTE (temperatureUpdated, fanStateUpdated)
 *      de cap nhat dashboard - mo phong vai tro mot "tool giam sat"
 *      (debugger/trace tool) gan vao RTE bus.
 *
 * MainWindow KHONG phai mot SWC va khong nam trong 4 layer chuan.
 */

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onSliderMoved(int value);
    void onTemperatureUpdated(float temperature);
    void onFanStateUpdated(FanState state);

private:
    void setupUi();
    void applyDashboardStyle();

    // ----- ASW instances -----
    TemperatureSWC* m_temperatureSWC;
    FanControlSWC*  m_fanControlSWC;

    // ----- Widgets: TemperatureSWC panel -----
    QSlider*       m_tempSlider;
    QLabel*        m_tempValueLabel;
    QProgressBar*  m_tempGauge;

    // ----- Widgets: FanControlSWC panel -----
    QFrame*        m_fanLed;
    QLabel*        m_fanStatusLabel;
    QLabel*        m_thresholdLabel;
};

#endif // MAINWINDOW_H
