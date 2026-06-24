#ifndef FANDRIVER_H
#define FANDRIVER_H

#include "../MCAL/DioDriver.h"

/*
 * ECU Abstraction Layer - FanDriver
 * ------------------------------------------------------------
 * Boc lop DioDriver (MCAL) thanh khai niem "Fan" co y nghia.
 * ASW phia tren chi can goi SetFanState(true/false), khong can
 * biet quat duoc dieu khien qua DIO channel nao.
 */

enum class FanState : uint8_t
{
    OFF = 0,
    ON  = 1
};

class FanDriver
{
public:
    static FanDriver& getInstance();

    void SetFanState(FanState state);
    FanState GetFanState() const;

private:
    FanDriver() = default;
    static constexpr Dio_ChannelType FAN_DIO_CHANNEL = 0;
};

#endif // FANDRIVER_H
