QT += core gui widgets

CONFIG += c++17

TARGET = AutosarQtDemo
TEMPLATE = app

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    ASW/TemperatureSWC.cpp \
    ASW/FanControlSWC.cpp \
    RTE/Rte.cpp \
    ECUAbstraction/TemperatureSensor.cpp \
    ECUAbstraction/FanDriver.cpp \
    MCAL/AdcDriver.cpp \
    MCAL/DioDriver.cpp

HEADERS += \
    MainWindow.h \
    ASW/TemperatureSWC.h \
    ASW/FanControlSWC.h \
    RTE/Rte.h \
    ECUAbstraction/TemperatureSensor.h \
    ECUAbstraction/FanDriver.h \
    MCAL/AdcDriver.h \
    MCAL/DioDriver.h
