#include "DioDriver.h"

DioDriver& DioDriver::getInstance()
{
    static DioDriver instance;
    return instance;
}

void DioDriver::Dio_WriteChannel(Dio_ChannelType channelId, Dio_LevelType level)
{
    if (channelId < 4) {
        m_channelState[channelId] = level;
    }
}

Dio_LevelType DioDriver::Dio_ReadChannel(Dio_ChannelType channelId) const
{
    if (channelId < 4) {
        return m_channelState[channelId];
    }
    return STD_LOW;
}
