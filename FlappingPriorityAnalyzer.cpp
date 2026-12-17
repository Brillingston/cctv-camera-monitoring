#include "FlappingPriorityAnalyzer.h"
#include "FeatureConfig.h"

#include <algorithm>
#include <ctime>

static bool isFlapping(const std::vector<CameraLog>& history, int& maxInWindow)
{
    std::vector<time_t> disconnectionTimes;

    for (size_t i = 0; i < history.size(); ++i)
    {
        if (history[i].getStatus() == "OFFLINE" &&
            (i == 0 || history[i - 1].getStatus() == "ONLINE"))
        {
            // Consecutive OFFLINE rows belong to one outage episode.
            disconnectionTimes.push_back(history[i].getLogTime());
        }
    }

    maxInWindow = 0;

    for (size_t i = 0; i < disconnectionTimes.size(); ++i)
    {
        int count = 0;
        for (size_t j = i; j < disconnectionTimes.size(); ++j)
        {
            double minutes = difftime(
                disconnectionTimes[j], disconnectionTimes[i]
            ) / 60.0;

            if (minutes <= FLAPPING_WINDOW_MINUTES)
                ++count;
            else
                break;
        }

        if (count > maxInWindow)
            maxInWindow = count;
    }

    return maxInWindow >= FLAPPING_DISCONNECTION_THRESHOLD;
}

std::vector<CameraFeatureResult> FlappingPriorityAnalyzer::analyze(
    const CameraAnalyzer& analyzer
)
{
    std::vector<CameraFeatureResult> results;
    const std::map<std::string, std::map<std::string, Camera> >& stores =
        analyzer.getCameras();

    for (std::map<std::string, std::map<std::string, Camera> >::const_iterator s =
             stores.begin(); s != stores.end(); ++s)
    {
        for (std::map<std::string, Camera>::const_iterator c =
                 s->second.begin(); c != s->second.end(); ++c)
        {
            CameraFeatureResult result;
            result.storeID = s->first;
            result.cameraID = c->first;
            result.importance = c->second.getImportance();
            result.riskScore = c->second.getRiskScore();
            result.priorityScore =
                result.riskScore * static_cast<double>(result.importance);

            if (result.priorityScore >= PRIORITY_CRITICAL_MIN)
                result.priorityLevel = "CRITICAL";
            else if (result.priorityScore >= PRIORITY_HIGH_MIN)
                result.priorityLevel = "HIGH";
            else if (result.priorityScore >= PRIORITY_MEDIUM_MIN)
                result.priorityLevel = "MEDIUM";
            else
                result.priorityLevel = "LOW";

            result.flapping = isFlapping(
                c->second.getHistory(),
                result.maxDisconnectionsInWindow
            );

            results.push_back(result);
        }
    }

    std::sort(results.begin(), results.end(),
        [](const CameraFeatureResult& a, const CameraFeatureResult& b)
        {
            if (a.priorityScore != b.priorityScore)
                return a.priorityScore > b.priorityScore;
            if (a.storeID != b.storeID)
                return a.storeID < b.storeID;
            return a.cameraID < b.cameraID;
        });

    return results;
}
