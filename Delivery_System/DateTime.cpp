#include "DateTime.h"
#include <sstream>
#include <iomanip>
#include <windows.h>

DateTime::DateTime() : timestamp(std::time(nullptr)) {}

DateTime::DateTime(std::time_t time) : timestamp(time) {}

std::string DateTime::toString() const {
    std::tm timeInfo;

#ifdef _WIN32
    localtime_s(&timeInfo, &timestamp);
#else
    localtime_r(&timestamp, &timeInfo);
#endif

    std::ostringstream oss;
    oss << std::put_time(&timeInfo, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

DateTime DateTime::now() {
    return DateTime(std::time(nullptr));
}

std::time_t DateTime::getTimestamp() const {
    return timestamp;
}