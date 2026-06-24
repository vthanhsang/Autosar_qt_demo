#include "MainWindow.h"
#include "RTE/Rte.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFont>
#include <QStyle>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    m_temperatureSWC = new TemperatureSWC(this);
    m_fanControlSWC  = new FanControlSWC(this);

    setupUi();
    applyDashboardStyle();

    // Dashboard (test bench) lang nghe RTE de cap nhat hien thi -
    // day chinh la diem "quan sat" he thong tu ben ngoai, khong
    // can biet SWC nao dang chay ben trong.
    connect(&Rte::getInstance(), &Rte::temperatureUpdated,
            this, &MainWindow::onTemperatureUpdated);
    connect(&Rte::getInstance(), &Rte::fanStateUpdated,
            this, &MainWindow::onFanStateUpdated);

    // Khoi dong 2 SWC - giong nhu OS khoi dong cac Task theo lich (Schedule Table)
    m_temperatureSWC->Start(200);
    m_fanControlSWC->Start(200);
}

void MainWindow::setupUi()
{
    setWindowTitle("AUTOSAR Qt Demo — ASW / RTE / ECU Abstraction / MCAL");
    resize(760, 420);

    auto* central = new QWidget(this);
    auto* rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(24, 24, 24, 24);
    rootLayout->setSpacing(20);

    // ===================== PANEL 1: TemperatureSWC =====================
    auto* tempGroup = new QGroupBox("SWC 1 · TemperatureSWC", central);
    tempGroup->setObjectName("tempGroup");
    auto* tempLayout = new QVBoxLayout(tempGroup);
    tempLayout->setSpacing(14);
    tempLayout->setContentsMargins(20, 24, 20, 20);

    auto* tempCaption = new QLabel("Cảm biến nhiệt độ (mô phỏng ADC)", tempGroup);
    tempCaption->setObjectName("caption");

    m_tempValueLabel = new QLabel("25.0 °C", tempGroup);
    m_tempValueLabel->setObjectName("bigValue");
    m_tempValueLabel->setAlignment(Qt::AlignCenter);

    m_tempGauge = new QProgressBar(tempGroup);
    m_tempGauge->setRange(-20, 120);
    m_tempGauge->setValue(25);
    m_tempGauge->setTextVisible(false);
    m_tempGauge->setOrientation(Qt::Horizontal);
    m_tempGauge->setFixedHeight(14);

    auto* sliderLabel = new QLabel("Kéo để thay đổi nhiệt độ cảm biến (giả lập tín hiệu ADC):", tempGroup);
    sliderLabel->setObjectName("hint");
    sliderLabel->setWordWrap(true);

    m_tempSlider = new QSlider(Qt::Horizontal, tempGroup);
    m_tempSlider->setRange(-20, 120);
    m_tempSlider->setValue(25);
    m_tempSlider->setSingleStep(1);

    auto* tempRangeRow = new QHBoxLayout();
    auto* minLabel = new QLabel("-20°C", tempGroup);
    auto* maxLabel = new QLabel("120°C", tempGroup);
    minLabel->setObjectName("rangeLabel");
    maxLabel->setObjectName("rangeLabel");
    tempRangeRow->addWidget(minLabel);
    tempRangeRow->addStretch();
    tempRangeRow->addWidget(maxLabel);

    m_thresholdLabel = new QLabel("Ngưỡng bật quạt: 40.0 °C", tempGroup);
    m_thresholdLabel->setObjectName("thresholdNote");

    tempLayout->addWidget(tempCaption);
    tempLayout->addWidget(m_tempValueLabel);
    tempLayout->addWidget(m_tempGauge);
    tempLayout->addSpacing(8);
    tempLayout->addWidget(sliderLabel);
    tempLayout->addWidget(m_tempSlider);
    tempLayout->addLayout(tempRangeRow);
    tempLayout->addStretch();
    tempLayout->addWidget(m_thresholdLabel);

    connect(m_tempSlider, &QSlider::valueChanged, this, &MainWindow::onSliderMoved);

    // ===================== PANEL 2: FanControlSWC =====================
    auto* fanGroup = new QGroupBox("SWC 2 · FanControlSWC", central);
    fanGroup->setObjectName("fanGroup");
    auto* fanLayout = new QVBoxLayout(fanGroup);
    fanLayout->setSpacing(14);
    fanLayout->setContentsMargins(20, 24, 20, 20);
    fanLayout->setAlignment(Qt::AlignTop);

    auto* fanCaption = new QLabel("Điều khiển quạt (qua DIO)", fanGroup);
    fanCaption->setObjectName("caption");

    // LED tron the hien trang thai quat - dung QFrame bo tron 100%
    m_fanLed = new QFrame(fanGroup);
    m_fanLed->setObjectName("fanLedOff");
    m_fanLed->setFixedSize(90, 90);

    auto* ledRow = new QHBoxLayout();
    ledRow->addStretch();
    ledRow->addWidget(m_fanLed);
    ledRow->addStretch();

    m_fanStatusLabel = new QLabel("FAN: OFF", fanGroup);
    m_fanStatusLabel->setObjectName("fanStatusOff");
    m_fanStatusLabel->setAlignment(Qt::AlignCenter);

    auto* flowCaption = new QLabel(
        "ASW → RTE → ECU Abstraction → MCAL\n"
        "(FanControlSWC chỉ gọi Rte_Write,\n"
        "không hề biết DioDriver tồn tại)",
        fanGroup);
    flowCaption->setObjectName("flowNote");
    flowCaption->setAlignment(Qt::AlignCenter);
    flowCaption->setWordWrap(true);

    fanLayout->addWidget(fanCaption);
    fanLayout->addSpacing(10);
    fanLayout->addLayout(ledRow);
    fanLayout->addWidget(m_fanStatusLabel);
    fanLayout->addStretch();
    fanLayout->addWidget(flowCaption);

    rootLayout->addWidget(tempGroup, 3);
    rootLayout->addWidget(fanGroup, 2);

    setCentralWidget(central);
}

void MainWindow::onSliderMoved(int value)
{
    // Nguoi dung (qua GUI) dong vai tro "the gioi vat ly" tac dong
    // truc tiep len MCU: ghi gia tri tho vao MCAL AdcDriver.
    // Day KHONG phai mot phan cua kien truc 4 layer - day la diem
    // "kich thich" he thong tu moi truong ben ngoai.
    float ratio = static_cast<float>(value - (-20)) / static_cast<float>(120 - (-20));
    Adc_ValueGroupType raw = static_cast<Adc_ValueGroupType>(ratio * 4095.0f);
    AdcDriver::getInstance().Sim_SetRawValue(0, raw);

    // Cap nhat hien thi truc tiep (slider hien thi gia tri dang keo,
    // con gia tri "chinh thuc" cua he thong se den qua RTE signal
    // sau khi TemperatureSWC chay runnable ke tiep).
    m_tempValueLabel->setText(QString("%1 °C").arg(static_cast<double>(value), 0, 'f', 1));
    m_tempGauge->setValue(value);
}

void MainWindow::onTemperatureUpdated(float temperature)
{
    // Day la du lieu "chinh thuc" da di qua dung chuoi
    // MCAL -> ECU Abstraction -> ASW(TemperatureSWC) -> RTE -> GUI
    m_tempValueLabel->setText(QString("%1 °C").arg(temperature, 0, 'f', 1));
    m_tempGauge->setValue(static_cast<int>(temperature));
}

void MainWindow::onFanStateUpdated(FanState state)
{
    bool isOn = (state == FanState::ON);

    m_fanLed->setObjectName(isOn ? "fanLedOn" : "fanLedOff");
    m_fanStatusLabel->setObjectName(isOn ? "fanStatusOn" : "fanStatusOff");
    m_fanStatusLabel->setText(isOn ? "FAN: ON" : "FAN: OFF");

    // Force Qt re-apply stylesheet vi objectName vua doi
    m_fanLed->style()->unpolish(m_fanLed);
    m_fanLed->style()->polish(m_fanLed);
    m_fanStatusLabel->style()->unpolish(m_fanStatusLabel);
    m_fanStatusLabel->style()->polish(m_fanStatusLabel);
}

void MainWindow::applyDashboardStyle()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #11161D;
        }
        QGroupBox {
            background-color: #161D26;
            border: 1px solid #232C38;
            border-radius: 12px;
            margin-top: 14px;
            font-size: 13px;
            font-weight: 600;
            color: #6FE3C4;
            padding-top: 6px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 16px;
            padding: 4px 8px;
            color: #6FE3C4;
        }
        QLabel#caption {
            color: #8794A3;
            font-size: 12px;
            font-weight: 500;
        }
        QLabel#bigValue {
            color: #F2F5F7;
            font-size: 40px;
            font-weight: 700;
            padding: 6px 0px;
        }
        QLabel#hint {
            color: #5C6B7A;
            font-size: 11px;
        }
        QLabel#rangeLabel {
            color: #475260;
            font-size: 10px;
        }
        QLabel#thresholdNote {
            color: #E8A33D;
            font-size: 11px;
            font-weight: 600;
        }
        QLabel#flowNote {
            color: #475260;
            font-size: 10px;
            line-height: 14px;
        }
        QSlider::groove:horizontal {
            height: 8px;
            background: #232C38;
            border-radius: 4px;
        }
        QSlider::handle:horizontal {
            background: #6FE3C4;
            width: 18px;
            height: 18px;
            margin: -5px 0;
            border-radius: 9px;
        }
        QSlider::sub-page:horizontal {
            background: #3FA98A;
            border-radius: 4px;
        }
        QProgressBar {
            background-color: #232C38;
            border: none;
            border-radius: 7px;
        }
        QProgressBar::chunk {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #3FA98A, stop:0.6 #E8A33D, stop:1 #D9534F);
            border-radius: 7px;
        }
        QFrame#fanLedOff {
            background-color: #2A323D;
            border: 4px solid #3A4452;
            border-radius: 45px;
        }
        QFrame#fanLedOn {
            background-color: #4ADE80;
            border: 4px solid #86F0AE;
            border-radius: 45px;
        }
        QLabel#fanStatusOff {
            color: #5C6B7A;
            font-size: 16px;
            font-weight: 700;
            letter-spacing: 2px;
        }
        QLabel#fanStatusOn {
            color: #4ADE80;
            font-size: 16px;
            font-weight: 700;
            letter-spacing: 2px;
        }
    )");
}
