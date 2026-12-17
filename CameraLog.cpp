#include "CameraLog.h"

CameraLog::CameraLog(
    std::string s,
    std::string c,
    std::string ts,
    std::string st,
    time_t t
)
    : storeID(s),
      cameraID(c),
      timestamp(ts),
      status(st),
      logTime(t)
{
}

std::string CameraLog::getStoreID() const
{
    return storeID;
}

std::string CameraLog::getCameraID() const
{
    return cameraID;
}

std::string CameraLog::getTimestamp() const
{
    return timestamp;
}

std::string CameraLog::getStatus() const
{
    return status;
}

time_t CameraLog::getLogTime() const
{
    return logTime;
}