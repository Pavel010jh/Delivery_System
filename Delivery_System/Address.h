#pragma once
#include <string>
#include <iostream>

class Address {
private:
    std::string street;
    std::string city;
    std::string postalCode;

public:
    Address(const std::string& street = "", const std::string& city = "",
        const std::string& postalCode = "");

    std::string getFullAddress() const;

    std::string getStreet() const;
    void setStreet(const std::string& street);

    std::string getCity() const;
    void setCity(const std::string& city);

    std::string getPostalCode() const;
    void setPostalCode(const std::string& postalCode);

    void display() const;
};