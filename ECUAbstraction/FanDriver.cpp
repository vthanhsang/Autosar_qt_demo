#include "FanDriver.h"

FanDriver& FanDriver::getInstance()
{
    static FanDriver instance;
    return instance;
}

void FanDriver::SetFanState(FanState state)
{
    Dio_LevelType level = (state == FanState::ON) ? STD_HIGH : STD_LOW;
    DioDriver::getInstance().Dio_WriteChannel(FAN_DIO_CHANNEL, level);
}

FanState FanDriver::GetFanState() const
{
    Dio_LevelType level = DioDriver::getInstance().Dio_ReadChannel(FAN_DIO_CHANNEL);
    return (level == STD_HIGH) ? FanState::ON : FanState::OFF;
}
