#ifndef TEMPERATURESENSOR_H
#define TEMPERATURESENSOR_H

#include "../MCAL/AdcDriver.h"

/*
 * ECU Abstraction Layer - TemperatureSensor
 * ------------------------------------------------------------
 * Day la diem khac biet quan trong giua ECU Abstraction va MCAL:
 * - MCAL chi biet "gia tri ADC tho" (0..4095), khong biet do la nhiet do.
 * - ECU Abstraction biet ANH XA tu raw ADC -> gia tri vat ly (do C),
 *   nhung VAN CHUA biet logic nghiep vu (vd: nguong bao chay la bao nhieu).
 *
 * Nho lop nay, ASW/RTE phia tren khong can biet ADC channel nao,
 * cong thuc chuyen doi nhu the nao -> doc lap phan cung (HW independence).
 */

class TemperatureSensor
{
public:
    static TemperatureSensor& getInstance();

    // Tra ve nhiet do da quy doi (don vi: do C), doc qua MCAL AdcDriver
    Std_ReturnType ReadTemperature(float* temperatureCelsius);

private:
    TemperatureSensor() = default;

    static constexpr uint8_t ADC_CHANNEL_TEMP = 0;
    static constexpr float ADC_MAX_VALUE      = 4095.0f; // 12-bit ADC
    static constexpr float TEMP_MIN_C         = -20.0f;
    static constexpr float TEMP_MAX_C         = 120.0f;
};

#endif // TEMPERATURESENSOR_H
