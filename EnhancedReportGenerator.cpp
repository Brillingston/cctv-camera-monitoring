#include "EnhancedReportGenerator.h"
#include "FlappingPriorityAnalyzer.h"
#include "FeatureConfig.h"

#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

void EnhancedReportGenerator::generateFeatureReport(
    const CameraAnalyzer& analyzer,
    const string& filename
)
{
    ofstream out(filename.c_str());
    if (!out)
    {
        cerr << "Unable to create feature report: " << filename << "\n";
        return;
    }

    vector<CameraFeatureResult> results =
        FlappingPriorityAnalyzer::analyze(analyzer);

    out << "============================================================\n"
        << " CCTV CAMERA FLAPPING AND PRIORITISED ALERT REPORT\n"
        << "============================================================\n"
        << fixed << setprecision(2);

    out << "\nCAMERA FLAPPING STATUS\n"
        << "Window: " << FLAPPING_WINDOW_MINUTES
        << " minutes | Threshold: "
        << FLAPPING_DISCONNECTION_THRESHOLD
        << " disconnections\n"
        << "------------------------------------------------------------\n";

    for (size_t i = 0; i < results.size(); ++i)
    {
        out << results[i].storeID << " | " << results[i].cameraID
            << " | " << (results[i].flapping ? "FLAPPING" : "NOT FLAPPING")
            << " | Max disconnections in window: "
            << results[i].maxDisconnectionsInWindow << "\n";
    }

    out << "\nPRIORITISED ALERTS (highest score first)\n"
        << "Priority Score = Risk Score x Importance\n"
        << "------------------------------------------------------------\n";

    for (size_t i = 0; i < results.size(); ++i)
    {
        out << i + 1 << ". "
            << results[i].cameraID
            << " | Store: " << results[i].storeID
            << " | Importance: " << results[i].importance
            << " | Risk Score: " << results[i].riskScore
            << " | Priority Score: " << results[i].priorityScore
            << " | Priority: " << results[i].priorityLevel
            << "\n";
    }

    out << "\nPRIORITY LEVEL THRESHOLDS\n"
        << "CRITICAL: score >= " << PRIORITY_CRITICAL_MIN << "\n"
        << "HIGH: score >= " << PRIORITY_HIGH_MIN << "\n"
        << "MEDIUM: score >= " << PRIORITY_MEDIUM_MIN << "\n"
        << "LOW: score < " << PRIORITY_MEDIUM_MIN << "\n"
        << "\nExisting risk score calculation and store health ranking are unchanged.\n";

    out.close();
    cout << "Feature report generated: " << filename << "\n";
}
