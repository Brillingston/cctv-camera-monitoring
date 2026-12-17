#include "Camera.h"
#include "Config.h"
#include <algorithm>
#include <cmath>
#include <sstream>

Camera::Camera(std::string s, std::string c)
    : cameraID(c),
      storeID(s),
      importance(1),
      hasMaster(false),
      uptime(0),
      downtime(0),
      packetLossAverage(0),
      latencyAverage(0),
      averageRecoveryTime(0),
      riskScore(0),
      disconnections(0),
      currentlyOffline(false),
      currentOfflineDuration(0),
      riskLevel("UNKNOWN"),
      maintenanceRecommendation("No recommendation; insufficient status data.")
{}

void Camera::setMaster(const CameraMaster& m)
{
    location = m.location;
    cameraType = m.cameraType;
    importance = m.importance;
    hasMaster = true;
}

void Camera::addLog(const CameraLog& l)
{
    statusHistory.push_back(l);
}

void Camera::addNetworkLog(const NetworkLog& l)
{
    (void)l;
}

void Camera::sortHistory()
{
    stable_sort(statusHistory.begin(), statusHistory.end(),
        [](const CameraLog& a, const CameraLog& b)
        {
            return a.getLogTime() < b.getLogTime();
        });
}

void Camera::calculateMetrics(time_t reportTime)
{
    uptime = downtime = 0;
    disconnections = 0;
    currentOfflineDuration = 0;
    currentlyOffline = false;
    hourlyFailures.clear();
    averageRecoveryTime = 0;

    sortHistory();

    if (statusHistory.empty())
    {
        riskLevel = "UNKNOWN";
        riskScore = 0;
        maintenanceRecommendation =
            "No status history available; verify camera connectivity and logging.";
        return;
    }

    double recoveryTotal = 0;
    int recovered = 0;
    time_t offlineStart = 0;
    bool inOffline = false;

    for (size_t i = 0; i < statusHistory.size(); ++i)
    {
        const CameraLog& cur = statusHistory[i];

        if (cur.getStatus() == "OFFLINE")
        {
            if (i == 0 || statusHistory[i - 1].getStatus() == "ONLINE")
            {
                ++disconnections;

                time_t eventTime = cur.getLogTime();
                tm* t = localtime(&eventTime);

                if (t)
                {
                    hourlyFailures[t->tm_hour]++;
                }

                offlineStart = cur.getLogTime();
                inOffline = true;
            }
        }
        else if (cur.getStatus() == "ONLINE" && inOffline)
        {
            recoveryTotal += difftime(cur.getLogTime(), offlineStart) / 60.0;
            ++recovered;
            inOffline = false;
        }

        time_t end = (i + 1 < statusHistory.size()
                          ? statusHistory[i + 1].getLogTime()
                          : reportTime);

        if (end < cur.getLogTime())
            continue;

        double mins = difftime(end, cur.getLogTime()) / 60.0;

        if (cur.getStatus() == "ONLINE")
            uptime += mins;
        else
            downtime += mins;
    }

    const CameraLog& last = statusHistory.back();

    if (last.getStatus() == "OFFLINE")
    {
        currentlyOffline = true;
        currentOfflineDuration =
            std::max(0.0, difftime(reportTime, last.getLogTime()) / 60.0);
    }

    if (recovered)
        averageRecoveryTime = recoveryTotal / recovered;

    calculateRisk();
}

void Camera::setNetworkMetrics(double p, double l)
{
    packetLossAverage = p;
    latencyAverage = l;
}

void Camera::calculateRisk()
{
    if (statusHistory.empty())
    {
        riskLevel = "UNKNOWN";
        riskScore = 0;
        maintenanceRecommendation =
            "No status history available; verify camera connectivity and logging.";
        return;
    }

    double d = std::min(100.0, getDowntimePercentage());
    double c = std::min(100.0, (disconnections / MAX_DISCONNECTION_SCORE) * 100.0);
    double p = std::min(100.0, (packetLossAverage / MAX_PACKET_LOSS) * 100.0);
    double l = std::min(100.0, (latencyAverage / MAX_LATENCY) * 100.0);

    riskScore = d * 0.35 + c * 0.25 + p * 0.20 + l * 0.20;

    riskLevel = riskScore >= HIGH_RISK_LIMIT
                    ? "HIGH"
                    : (riskScore >= MEDIUM_RISK_LIMIT ? "MEDIUM" : "LOW");

    if (getUptimePercentage() < 70)
    {
        maintenanceRecommendation =
            "Urgent inspection: low uptime; check power, cabling and camera hardware.";
    }
    else if (disconnections >= FREQUENT_DISCONNECTION_LIMIT)
    {
        maintenanceRecommendation =
            "Inspect network stability and camera power; repeated disconnections detected.";
    }
    else if (packetLossAverage >= 5.0 || latencyAverage >= 100.0)
    {
        maintenanceRecommendation =
            "Ask network administrator to inspect packet loss, latency and switch connectivity.";
    }
    else if (currentlyOffline)
    {
        maintenanceRecommendation =
            "Restore camera connectivity and verify that it returns ONLINE.";
    }
    else
    {
        maintenanceRecommendation =
            "No immediate maintenance action indicated; continue routine monitoring.";
    }
}

std::string Camera::getCameraID() const
{
    return cameraID;
}

std::string Camera::getStoreID() const
{
    return storeID;
}

std::string Camera::getLocation() const
{
    return location;
}

std::string Camera::getCameraType() const
{
    return cameraType;
}

int Camera::getImportance() const
{
    return importance;
}

double Camera::getUptime() const
{
    return uptime;
}

double Camera::getDowntime() const
{
    return downtime;
}

double Camera::getUptimePercentage() const
{
    double t = uptime + downtime;
    return t > 0 ? uptime / t * 100 : 0;
}

double Camera::getDowntimePercentage() const
{
    double t = uptime + downtime;
    return t > 0 ? downtime / t * 100 : 0;
}

int Camera::getDisconnections() const
{
    return disconnections;
}

bool Camera::isOffline() const
{
    return currentlyOffline;
}

double Camera::getCurrentOfflineDuration() const
{
    return currentOfflineDuration;
}

bool Camera::hasFrequentDisconnections() const
{
    return disconnections >= FREQUENT_DISCONNECTION_LIMIT;
}

bool Camera::isOfflineBeyondThreshold() const
{
    return currentlyOffline &&
           currentOfflineDuration >= OFFLINE_THRESHOLD_MINUTES;
}

double Camera::getAveragePacketLoss() const
{
    return packetLossAverage;
}

double Camera::getAverageLatency() const
{
    return latencyAverage;
}

double Camera::getAverageRecoveryTime() const
{
    return averageRecoveryTime;
}

double Camera::getRiskScore() const
{
    return riskScore;
}

std::string Camera::getRiskLevel() const
{
    return riskLevel;
}

std::string Camera::getMaintenanceRecommendation() const
{
    return maintenanceRecommendation;
}

const std::map<int, int>& Camera::getHourlyFailures() const
{
    return hourlyFailures;
}

const std::vector<CameraLog>& Camera::getHistory() const
{
    return statusHistory;
}