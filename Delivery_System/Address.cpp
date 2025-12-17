#include "Address.h"
#include "utils.h"
#include <windows.h>

Address::Address(const std::string& street, const std::string& city,
    const std::string& postalCode)
    : street(street), city(city), postalCode(postalCode) {
}

std::string Address::getFullAddress() const {
    return street + ", " + city + ", " + postalCode;
}

std::string Address::getStreet() const { return street; }
void Address::setStreet(const std::string& street) { this->street = street; }

std::string Address::getCity() const { return city; }
void Address::setCity(const std::string& city) { this->city = city; }

std::string Address::getPostalCode() const { return postalCode; }
void Address::setPostalCode(const std::string& postalCode) { this->postalCode = postalCode; }

void Address::display() const {
    using namespace TableFormatter;

    std::cout << "+------------------------------------------------------------+\n";
    std::cout << "| АДРЕС                                                      |\n";
    std::cout << "+------------------------------------------------------------+\n";
    std::cout << "| Улица, дом: " << std::left << std::setw(47) << street << "|\n";
    std::cout << "| Город:      " << std::setw(47) << city << "|\n";
    std::cout << "| Индекс:     " << std::setw(47) << postalCode << "|\n";
    std::cout << "+------------------------------------------------------------+\n";
}