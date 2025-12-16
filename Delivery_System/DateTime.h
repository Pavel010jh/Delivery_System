#pragma once
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

class DateTime {
private:
    std::time_t timestamp;

public:
    DateTime();
    DateTime(std::time_t time);

    std::string toString() const;
    static DateTime now();

    std::time_t getTimestamp() const;
};