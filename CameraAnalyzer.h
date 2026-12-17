#ifndef CAMERA_ANALYZER_H
#define CAMERA_ANALYZER_H

#include <map>
#include <string>
#include <vector>

#include "Camera.h"

class CameraAnalyzer
{
    std::map<std::string, std::map<std::string, Camera> > cameras;

public:

    void loadMasterData(const std::vector<CameraMaster>& masters);

    void loadCameras(const std::vector<CameraLog>& logs);

    void analyze(
        time_t reportTime,
        const std::vector<NetworkLog>& networkLogs = std::vector<NetworkLog>()
    );

    const std::map<std::string, std::map<std::string, Camera> >&
    getCameras() const;

    std::vector<std::pair<std::string, double> >
    getStoreHealthRanking() const;
};

#endif