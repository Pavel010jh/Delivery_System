#include "Tariff.h"
#include <iomanip>
#include <sstream>

Tariff::Tariff(const std::string& name, double deliveryPrice)
    : name(name), deliveryPrice(deliveryPrice) {
}

double Tariff::calculateCost(double value) const {
    return value + deliveryPrice;
}

std::string Tariff::getName() const {
    return name;
}

double Tariff::getDeliveryPrice() const {
    return deliveryPrice;
}

void Tariff::display() const {
    std::cout << " " << name << " (доставка: " << deliveryPrice << " руб.)";
}

StandardTariff::StandardTariff()
    : Tariff("—тандартный", 500) {
} 

ExpressTariff::ExpressTariff()
    : Tariff("Ёкспресс", 1000) {
}  

void ExpressTariff::display() const {
    std::cout << " " << name << " (экспресс доставка: " << deliveryPrice << " руб.)";
}

EconomyTariff::EconomyTariff()
    : Tariff("Ёконом", 200) {
}