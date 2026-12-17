#ifndef NETWORK_LOG_H
#define NETWORK_LOG_H

#include <string>
#include <ctime>

struct NetworkLog
{
    std::string cameraID, timestamp;
    time_t logTime;
    double packetLoss, latency;
};

#endif