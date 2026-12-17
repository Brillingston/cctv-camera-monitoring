#include "CSVReader.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>

using namespace std;

static string trimCopy(string s)
{
    size_t a = s.find_first_not_of(" \t\r\n\"");
    size_t b = s.find_last_not_of(" \t\r\n\"");

    return a == string::npos ? "" : s.substr(a, b - a + 1);
}

static vector<string> splitSimple(const string& line)
{
    vector<string> v;
    string x;
    stringstream ss(line);

    while (getline(ss, x, ','))
    {
        v.push_back(trimCopy(x));
    }

    return v;
}

time_t CSVReader::convertTimestamp(const string& value)
{
    const char* formats[] =
    {
        "%Y-%m-%d %H:%M:%S",
        "%Y-%m-%d %H:%M"
    };

    for (int i = 0; i < 2; ++i)
    {
        tm t = {};
        stringstream ss(value);

        ss >> get_time(&t, formats[i]);

        if (!ss.fail())
        {
            t.tm_isdst = -1;
            time_t out = mktime(&t);

            if (out != (time_t)-1)
            {
                return out;
            }
        }
    }

    throw runtime_error("Invalid timestamp: " + value);
}

vector<CameraLog> CSVReader::readFile(const string& filename)
{
    vector<CameraLog> out;
    ifstream f(filename.c_str());

    if (!f)
    {
        cerr << "Error: Cannot open " << filename << "\n";
        return out;
    }

    string line;
    getline(f, line);

    int n = 1;

    while (getline(f, line))
    {
        ++n;

        if (trimCopy(line).empty())
            continue;

        vector<string> c = splitSimple(line);

        if (c.size() != 4)
        {
            cerr << "Skipping malformed row " << n
                 << " in " << filename << "\n";
            continue;
        }

        transform(c[3].begin(), c[3].end(), c[3].begin(),
            [](unsigned char x)
            {
                return (char)toupper(x);
            });

        if (c[0].empty() || c[1].empty() ||
            (c[3] != "ONLINE" && c[3] != "OFFLINE"))
        {
            cerr << "Skipping invalid row " << n
                 << " in " << filename << "\n";
            continue;
        }

        try
        {
            out.push_back(
                CameraLog(c[0], c[1], c[2], c[3], convertTimestamp(c[2]))
            );
        }
        catch (const exception& e)
        {
            cerr << e.what() << " (row " << n << ")\n";
        }
    }

    return out;
}

vector<CameraMaster> CSVReader::readMasterFile(const string& filename)
{
    vector<CameraMaster> out;
    ifstream f(filename.c_str());

    if (!f)
    {
        cerr << "Warning: Cannot open optional master file "
             << filename << "\n";
        return out;
    }

    string line;
    getline(f, line);

    int n = 1;

    while (getline(f, line))
    {
        ++n;

        if (trimCopy(line).empty())
            continue;

        vector<string> c = splitSimple(line);

        if (c.size() < 8)
        {
            cerr << "Skipping malformed master row " << n << "\n";
            continue;
        }

        CameraMaster m;

        m.storeID = c[0];
        m.cameraID = c[1];
        m.location = c[2];
        m.cameraType = c[3];

        try
        {
            m.importance = stoi(c[4]);
            m.ipAddress = c[5];
            m.port = stoi(c[6]);

            string flag = c[7];

            transform(flag.begin(), flag.end(), flag.begin(),
                [](unsigned char x)
                {
                    return (char)toupper(x);
                });

            m.heartbeatEnabled =
                (flag == "YES" || flag == "TRUE" || flag == "1");

            out.push_back(m);
        }
        catch (...)
        {
            cerr << "Skipping invalid master row " << n << "\n";
        }
    }

    return out;
}

vector<NetworkLog> CSVReader::readNetworkFile(const string& filename)
{
    vector<NetworkLog> out;
    ifstream f(filename.c_str());

    if (!f)
    {
        cerr << "Warning: Cannot open optional network file "
             << filename << "\n";
        return out;
    }

    string line;
    getline(f, line);

    int n = 1;

    while (getline(f, line))
    {
        ++n;

        if (trimCopy(line).empty())
            continue;

        vector<string> c = splitSimple(line);

        if (c.size() != 4)
        {
            cerr << "Skipping malformed network row " << n << "\n";
            continue;
        }

        try
        {
            NetworkLog x;

            x.timestamp = c[0];
            x.cameraID = c[1];
            x.logTime = convertTimestamp(c[0]);
            x.packetLoss = stod(c[2]);
            x.latency = stod(c[3]);

            if (x.packetLoss < 0 || x.latency < 0)
                throw runtime_error("negative network metric");

            out.push_back(x);
        }
        catch (const exception& e)
        {
            cerr << "Skipping network row " << n
                 << ": " << e.what() << "\n";
        }
    }

    return out;
}