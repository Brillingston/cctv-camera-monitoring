#include "CameraAnalyzer.h"
#include <algorithm>

void CameraAnalyzer::loadMasterData(const std::vector<CameraMaster>& masters)
{
    for (size_t i = 0; i < masters.size(); ++i)
    {
        const CameraMaster& m = masters[i];

        std::map<std::string, Camera>& store = cameras[m.storeID];

        if (store.find(m.cameraID) == store.end())
        {
            store.insert(std::make_pair(
                m.cameraID,
                Camera(m.storeID, m.cameraID)
            ));
        }

        store.find(m.cameraID)->second.setMaster(m);
    }
}

void CameraAnalyzer::loadCameras(const std::vector<CameraLog>& logs)
{
    for (size_t i = 0; i < logs.size(); ++i)
    {
        const CameraLog& l = logs[i];

        std::map<std::string, Camera>& store = cameras[l.getStoreID()];

        if (store.find(l.getCameraID()) == store.end())
        {
            store.insert(std::make_pair(
                l.getCameraID(),
                Camera(l.getStoreID(), l.getCameraID())
            ));
        }

        store.find(l.getCameraID())->second.addLog(l);
    }
}

void CameraAnalyzer::analyze(time_t t, const std::vector<NetworkLog>& n)
{
    for (std::map<std::string, std::map<std::string, Camera> >::iterator s = cameras.begin();
         s != cameras.end(); ++s)
    {
        for (std::map<std::string, Camera>::iterator c = s->second.begin();
             c != s->second.end(); ++c)
        {
            c->second.calculateMetrics(t);

            double p = 0, l = 0;
            int count = 0;

            for (size_t i = 0; i < n.size(); ++i)
            {
                if (n[i].cameraID == c->first)
                {
                    p += n[i].packetLoss;
                    l += n[i].latency;
                    ++count;
                }
            }

            if (count)
            {
                c->second.setNetworkMetrics(p / count, l / count);
            }

            c->second.calculateRisk();
        }
    }
}

const std::map<std::string, std::map<std::string, Camera> >&
CameraAnalyzer::getCameras() const
{
    return cameras;
}

std::vector<std::pair<std::string, double> >
CameraAnalyzer::getStoreHealthRanking() const
{
    std::vector<std::pair<std::string, double> > v;

    for (std::map<std::string, std::map<std::string, Camera> >::const_iterator s = cameras.begin();
         s != cameras.end(); ++s)
    {
        double total = 0, weight = 0;

        for (std::map<std::string, Camera>::const_iterator c = s->second.begin();
             c != s->second.end(); ++c)
        {
            double w = c->second.getImportance() > 0
                           ? c->second.getImportance()
                           : 1;

            total += c->second.getUptimePercentage() * w;
            weight += w;
        }

        if (weight > 0)
        {
            v.push_back(std::make_pair(s->first, total / weight));
        }
    }

    std::sort(v.begin(), v.end(),
        [](const std::pair<std::string, double>& a,
           const std::pair<std::string, double>& b)
        {
            return a.second > b.second;
        });

    return v;
}