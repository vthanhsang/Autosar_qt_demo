#ifndef ADCDRIVER_H
#define ADCDRIVER_H

#include <cstdint>

/*
 * MCAL Layer - AdcDriver
 * ------------------------------------------------------------
 * Mo phong driver ADC mut nhat trong AUTOSAR.
 * Trong thuc te, layer nay se truy cap truc tiep register cua
 * MCU (vi du STM32 ADC1->DR). O day ta gia lap bang 1 bien
 * noi (raw value) co the set tu GUI thong qua QSlider.
 *
 * Std_ReturnType la kieu tra ve chuan AUTOSAR: E_OK / E_NOT_OK
 */

typedef uint8_t Std_ReturnType;
#define E_OK      0x00u
#define E_NOT_OK  0x01u

typedef uint16_t Adc_ValueGroupType; // gia tri ADC tho 0..4095 (12-bit)

class AdcDriver
{
public:
    static AdcDriver& getInstance();

    // Adc_ReadGroup: API chuan MCAL, doc gia tri tho tu "phan cung"
    Std_ReturnType Adc_ReadGroup(uint8_t channelId, Adc_ValueGroupType* value);

    // Ham rieng cho mo phong: GUI goi ham nay de "ghi" gia tri cam bien
    void Sim_SetRawValue(uint8_t channelId, Adc_ValueGroupType rawValue);

private:
    AdcDriver() = default;
    Adc_ValueGroupType m_channelValue[4] = {0, 0, 0, 0};
};

#endif // ADCDRIVER_H
