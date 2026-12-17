#ifndef CAMERA_MASTER_H
#define CAMERA_MASTER_H

#include <string>

struct CameraMaster
{
    std::string storeID, cameraID, location, cameraType, ipAddress;

    int importance, port;
    bool heartbeatEnabled;

    CameraMaster()
        : importance(1),
          port(80),
          heartbeatEnabled(false)
    {
    }
};

#endif