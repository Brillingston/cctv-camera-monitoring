#ifndef CAMERA_H
#define CAMERA_H

#include <string>
#include <vector>
#include <map>

#include "CameraLog.h"
#include "NetworkLog.h"
#include "CameraMaster.h"

class Camera
{
    std::string cameraID, storeID, location, cameraType;

    int importance;
    bool hasMaster;

    std::vector<CameraLog> statusHistory;

    double uptime, downtime, packetLossAverage, latencyAverage,
           averageRecoveryTime, riskScore;

    int disconnections;
    bool currentlyOffline;
    double currentOfflineDuration;

    std::map<int, int> hourlyFailures;

    std::string riskLevel, maintenanceRecommendation;

public:

    Camera(std::string store, std::string camera);

    void setMaster(const CameraMaster& master);
    void addLog(const CameraLog& log);
    void addNetworkLog(const NetworkLog& log);

    void sortHistory();
    void calculateMetrics(time_t reportTime);

    void setNetworkMetrics(double packetLoss, double latency);
    void calculateRisk();

    std::string getCameraID() const;
    std::string getStoreID() const;
    std::string getLocation() const;
    std::string getCameraType() const;
    int getImportance() const;

    double getUptime() const;
    double getDowntime() const;
    double getUptimePercentage() const;
    double getDowntimePercentage() const;

    int getDisconnections() const;
    bool isOffline() const;
    double getCurrentOfflineDuration() const;

    bool hasFrequentDisconnections() const;
    bool isOfflineBeyondThreshold() const;

    double getAveragePacketLoss() const;
    double getAverageLatency() const;
    double getAverageRecoveryTime() const;

    double getRiskScore() const;
    std::string getRiskLevel() const;
    std::string getMaintenanceRecommendation() const;

    const std::map<int, int>& getHourlyFailures() const;
    const std::vector<CameraLog>& getHistory() const;
};

#endif