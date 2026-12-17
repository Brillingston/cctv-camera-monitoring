#ifndef CAMERA_LOG_H
#define CAMERA_LOG_H

#include <string>
#include <ctime>

class CameraLog
{
    std::string storeID, cameraID, timestamp, status;

    time_t logTime;

public:

    CameraLog(
        std::string store,
        std::string camera,
        std::string time,
        std::string state,
        time_t t
    );

    std::string getStoreID() const;
    std::string getCameraID() const;

    std::string getTimestamp() const;
    std::string getStatus() const;
    time_t getLogTime() const;
};

#endif