#include "HeartbeatMonitor.h"
#include "Config.h"

#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <thread>
#include <chrono>
#include <map>
#include <cstdio>

static bool pingHost(const std::string& ip)
{
    if (ip.empty())
        return false;

    std::ostringstream cmd;

#ifdef _WIN32
    cmd << "ping -n 1 -w "
        << (HEARTBEAT_TIMEOUT_SECONDS * 1000)
        << " \"" << ip << "\" > NUL 2>&1";
#else
    cmd << "ping -c 1 -W "
        << HEARTBEAT_TIMEOUT_SECONDS
        << " \"" << ip << "\" >/dev/null 2>&1";
#endif

    return std::system(cmd.str().c_str()) == 0;
}

void HeartbeatMonitor::run(
    const std::vector<CameraMaster>& masters,
    const std::string& filename
)
{
    bool enabled = false;

    for (size_t i = 0; i < masters.size(); ++i)
    {
        if (masters[i].heartbeatEnabled)
            enabled = true;
    }

    if (!enabled)
    {
        std::cout << "Heartbeat check skipped: no cameras have HeartbeatEnabled=YES.\n";
        return;
    }

    std::ofstream out(filename.c_str());

    if (!out)
    {
        std::cerr << "Cannot create heartbeat output: "
                  << filename << "\n";
        return;
    }

    out << "Timestamp,StoreID,CameraID,IPAddress,Reachability\n";

    std::time_t start = std::time(0);
    std::map<std::string, int> failures;

    while (std::difftime(std::time(0), start) < HEARTBEAT_MONITORING_SECONDS)
    {
        for (size_t i = 0; i < masters.size(); ++i)
        {
            const CameraMaster& m = masters[i];

            if (!m.heartbeatEnabled)
                continue;

            bool ok = pingHost(m.ipAddress);

            if (ok)
                failures[m.cameraID] = 0;
            else
                failures[m.cameraID]++;

            std::time_t now = std::time(0);

            char stamp[32];

            std::tm* tmv = std::localtime(&now);

            if (tmv)
            {
                std::strftime(
                    stamp,
                    sizeof(stamp),
                    "%Y-%m-%d %H:%M:%S",
                    tmv
                );
            }
            else
            {
                std::snprintf(
                    stamp,
                    sizeof(stamp),
                    "unknown"
                );
            }

            out << stamp << ","
                << m.storeID << ","
                << m.cameraID << ","
                << m.ipAddress << ","
                << (ok ? "REACHABLE" : "UNREACHABLE")
                << "\n";

            if (failures[m.cameraID] >= HEARTBEAT_FAILURE_LIMIT)
            {
                std::cout << "Heartbeat warning: "
                          << m.cameraID
                          << " failed consecutive checks.\n";
            }
        }

        out.flush();

        if (std::difftime(std::time(0), start)
            + HEARTBEAT_INTERVAL_SECONDS
            < HEARTBEAT_MONITORING_SECONDS)
        {
            std::this_thread::sleep_for(
                std::chrono::seconds(HEARTBEAT_INTERVAL_SECONDS)
            );
        }
    }

    out.close();

    std::cout << "Heartbeat results saved to "
              << filename << "\n";
}