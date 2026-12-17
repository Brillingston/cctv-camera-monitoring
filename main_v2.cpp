#include <iostream>
#include <vector>
#include <ctime>

#include "CameraLog.h"
#include "Camera.h"
#include "CSVReader.h"
#include "CameraAnalyzer.h"
#include "ReportGenerator.h"
#include "HeartbeatMonitor.h"
#include "EnhancedReportGenerator.h"

int main()
{
    // Add-on entry point: original main.cpp remains unchanged.
    const std::string statusFile = "camera_logs_2.csv";
    const std::string masterFile = "camera_master_2.csv";
    const std::string networkFile = "network_log_2.csv";

    std::cout << "CCTV CAMERA MONITORING SYSTEM (DATASET 2) STARTED\n";

    std::vector<CameraLog> logs = CSVReader::readFile(statusFile);
    if (logs.empty())
    {
        std::cerr << "No valid camera records found in "
                  << statusFile << ".\n";
        return 1;
    }

    std::vector<CameraMaster> masters =
        CSVReader::readMasterFile(masterFile);
    std::vector<NetworkLog> network =
        CSVReader::readNetworkFile(networkFile);

    if (masters.empty())
    {
        std::cerr << "No camera master records found in "
                  << masterFile << ".\n";
        return 1;
    }

    CameraAnalyzer analyzer;
    analyzer.loadMasterData(masters);
    analyzer.loadCameras(logs);

    time_t reportTime = logs[0].getLogTime();
    for (size_t i = 1; i < logs.size(); ++i)
    {
        if (logs[i].getLogTime() > reportTime)
            reportTime = logs[i].getLogTime();
    }

    analyzer.analyze(reportTime, network);

    // Reuse the existing report generator without changing its implementation.
    ReportGenerator::generateReport(
        analyzer,
        "camera_health_report_2.txt"
    );

    // New add-on report: flapping detection and importance-weighted priorities.
    EnhancedReportGenerator::generateFeatureReport(
        analyzer,
        "camera_feature_report_2.txt"
    );

    HeartbeatMonitor::run(masters, "heartbeat_status_2.csv");

    std::cout << "\nProcessing complete. Original source files and CSV files "
              << "were not modified.\n";
    return 0;
}
