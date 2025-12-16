#include "Parcel.h"
#include "utils.h"
#include <iomanip>

Parcel::Parcel(const std::string& description, double estimatedValue)
    : description(description), estimatedValue(estimatedValue) {
}

std::string Parcel::getDescription() const { return description; }
double Parcel::getEstimatedValue() const { return estimatedValue; }

void Parcel::display() const {
    using namespace TableFormatter;

    std::cout << "+-----------------------------------------------------------------+\n";
    std::cout << "| ПОСЫЛКА                                                         |\n";
    std::cout << "+-----------------------------------------------------------------+\n";
    std::cout << "| Описание:          " << std::setw(45) <<
        (description.length() > 40 ? description.substr(0, 37) + "..." : description) << "|\n";
    std::cout << "| Стоимость товара:  " << std::setw(45) <<
        std::to_string((int)estimatedValue) + " руб." << "|\n";
    std::cout << "+-----------------------------------------------------------------+\n";
}