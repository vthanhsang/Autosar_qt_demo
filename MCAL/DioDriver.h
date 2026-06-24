#ifndef DIODRIVER_H
#define DIODRIVER_H

#include <cstdint>
#include "AdcDriver.h" // tai su dung Std_ReturnType

/*
 * MCAL Layer - DioDriver
 * ------------------------------------------------------------
 * Mo phong driver DIO (Digital I/O) chuan AUTOSAR.
 * API thuc te: Dio_WriteChannel(Dio_ChannelType, Dio_LevelType)
 * O day ta gia lap 1 "chan GPIO" dieu khien quat lam mat.
 */

typedef uint8_t Dio_ChannelType;
typedef uint8_t Dio_LevelType;

#define STD_LOW   0x00u
#define STD_HIGH  0x01u

class DioDriver
{
public:
    static DioDriver& getInstance();

    // Dio_WriteChannel: API chuan MCAL, ghi muc logic ra "chan GPIO"
    void Dio_WriteChannel(Dio_ChannelType channelId, Dio_LevelType level);

    // Dio_ReadChannel: doc lai trang thai hien tai cua chan (dung cho GUI)
    Dio_LevelType Dio_ReadChannel(Dio_ChannelType channelId) const;

private:
    DioDriver() = default;
    Dio_LevelType m_channelState[4] = {STD_LOW, STD_LOW, STD_LOW, STD_LOW};
};

#endif // DIODRIVER_H
