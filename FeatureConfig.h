#ifndef FEATURE_CONFIG_H
#define FEATURE_CONFIG_H

// Add-on feature settings. Existing Config.h and its thresholds remain untouched.
const int FLAPPING_WINDOW_MINUTES = 10;
const int FLAPPING_DISCONNECTION_THRESHOLD = 3;

// Priority levels are based on Priority Score = existing Risk Score * Importance.
const double PRIORITY_CRITICAL_MIN = 250.0;
const double PRIORITY_HIGH_MIN = 150.0;
const double PRIORITY_MEDIUM_MIN = 50.0;

#endif
