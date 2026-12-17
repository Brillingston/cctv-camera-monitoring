#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H
#include <string>
#include "CameraAnalyzer.h"
class ReportGenerator { public: static void generateReport(const CameraAnalyzer& analyzer,const std::string& filename); };
#endif
