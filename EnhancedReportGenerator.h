#ifndef ENHANCED_REPORT_GENERATOR_H
#define ENHANCED_REPORT_GENERATOR_H

#include <string>
#include "CameraAnalyzer.h"

class EnhancedReportGenerator
{
public:
    static void generateFeatureReport(
        const CameraAnalyzer& analyzer,
        const std::string& filename
    );
};

#endif
