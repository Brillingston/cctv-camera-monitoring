#ifndef HEARTBEAT_MONITOR_H
#define HEARTBEAT_MONITOR_H
#include <string>
#include <vector>
#include "CameraMaster.h"
class HeartbeatMonitor { public: static void run(const std::vector<CameraMaster>& masters,const std::string& outputFile); };
#endif
