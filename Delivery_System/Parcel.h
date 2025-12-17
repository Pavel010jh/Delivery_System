#pragma once
#include <string>

class Parcel {
private:
    std::string description;
    double estimatedValue;  

public:
    Parcel(const std::string& description = "", double estimatedValue = 0.0);

    std::string getDescription() const;
    double getEstimatedValue() const;

    void display() const;
};