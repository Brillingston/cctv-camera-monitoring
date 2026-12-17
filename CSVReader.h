#ifndef CSV_READER_H
#define CSV_READER_H

#include <string>
#include <vector>

#include "CameraLog.h"
#include "CameraMaster.h"
#include "NetworkLog.h"

class CSVReader
{
public:

    static time_t convertTimestamp(const std::string& timestamp);

    static std::vector<CameraLog> readFile(
        const std::string& filename
    );

    static std::vector<CameraMaster> readMasterFile(
        const std::string& filename
    );

    static std::vector<NetworkLog> readNetworkFile(
        const std::string& filename
    );
};

#endif