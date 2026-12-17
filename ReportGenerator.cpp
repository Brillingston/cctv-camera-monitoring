#include "ReportGenerator.h"
#include "Config.h"
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

void ReportGenerator::generateReport(const CameraAnalyzer& a, const string& filename) {
    ofstream r(filename.c_str());
    if (!r) {
        cerr << "Unable to create report: " << filename << "\n";
        return;
    }

    r << "============================================================\n"
      << " CCTV CAMERA HEALTH AND RISK REPORT\n"
      << "============================================================\n"
      << fixed << setprecision(2);

    const auto& stores = a.getCameras();
    for (auto s = stores.begin(); s != stores.end(); ++s) {
        r << "\nSTORE ID: " << s->first << "\n"
          << "------------------------------------------------------------\n";

        int online = 0, offline = 0;

        for (auto c = s->second.begin(); c != s->second.end(); ++c) {
            const Camera& x = c->second;
            if (x.isOffline())
                ++offline;
            else
                ++online;

            r << "\nCamera ID: " << x.getCameraID() << "\n"
              << "Location: " << (x.getLocation().empty() ? "Not supplied" : x.getLocation()) << "\n"
              << "Camera Type: " << (x.getCameraType().empty() ? "Not supplied" : x.getCameraType()) << "\n"
              << "Current Status: " << (x.isOffline() ? "OFFLINE" : "ONLINE") << "\n"
              << "Uptime: " << x.getUptime() << " minutes (" << x.getUptimePercentage() << "%)\n"
              << "Downtime: " << x.getDowntime() << " minutes (" << x.getDowntimePercentage() << "%)\n"
              << "Disconnections: " << x.getDisconnections() << "\n"
              << "Average Recovery Time: " << x.getAverageRecoveryTime() << " minutes\n"
              << "Average Packet Loss: " << x.getAveragePacketLoss() << "%\n"
              << "Average Latency: " << x.getAverageLatency() << " ms\n"
              << "Risk Score: " << x.getRiskScore() << " / 100 (" << x.getRiskLevel() << ")\n"
              << "Maintenance Recommendation: " << x.getMaintenanceRecommendation() << "\n";

            if (x.isOfflineBeyondThreshold())
                r << "CRITICAL ALERT: Offline for " << x.getCurrentOfflineDuration() << " minutes.\n";

            if (!x.getHourlyFailures().empty()) {
                r << "Hourly disconnection counts:\n";
                for (auto h = x.getHourlyFailures().begin(); h != x.getHourlyFailures().end(); ++h)
                    r << " Hour " << h->first << ":00 - " << h->second << " failure(s)"
                      << (h->second >= HOURLY_FAILURE_LIMIT ? " [REPEATED FAILURE PATTERN]" : "") << "\n";
            }

            r << "Status history:\n";
            for (const auto& log : x.getHistory())
                r << " " << log.getTimestamp() << " -> " << log.getStatus() << "\n";
        }

        r << "\nSTORE SUMMARY\n"
          << "Cameras: " << s->second.size() << " | Online: " << online << " | Offline: " << offline << "\n";
    }

    r << "\n============================================================\n"
      << "STORE HEALTH RANKING (importance-weighted uptime)\n";

    vector<pair<string, double> > rank = a.getStoreHealthRanking();
    for (size_t i = 0; i < rank.size(); ++i)
        r << i + 1 << ". " << rank[i].first << " - " << rank[i].second << "% uptime\n";

    r << "\nROLE-BASED ALERT SUMMARY\n"
      << "[STORE MANAGER] Review current offline cameras and extended outages.\n"
      << "[NETWORK ADMIN] Review packet loss, latency and repeated hourly disconnections.\n"
      << "[REGIONAL MANAGER] Compare store health ranking and high-risk cameras.\n\n"
      << "Note: Risk score is a configurable rule-based indicator, not a machine-learning prediction or failure probability.\n"
      << "Report generated successfully.\n";

    r.close();
    cout << "Report generated: " << filename << "\n";
}
