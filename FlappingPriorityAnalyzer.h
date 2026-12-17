#ifndef FLAPPING_PRIORITY_ANALYZER_H
#define FLAPPING_PRIORITY_ANALYZER_H

#include <string>
#include <vector>
#include "CameraAnalyzer.h"

struct CameraFeatureResult
{
    std::string storeID;
    std::string cameraID;
    int importance;
    double riskScore;
    double priorityScore;
    std::string priorityLevel;
    bool flapping;
    int maxDisconnectionsInWindow;
};

class FlappingPriorityAnalyzer
{
public:
    static std::vector<CameraFeatureResult> analyze(
        const CameraAnalyzer& analyzer
    );
};

#endif
