#pragma once
#include "Address.h"
#include <string>
#include <vector>

class Order;

class Client {
private:
    int id;
    std::string name;
    std::string phoneNumber;
    std::string email;
    Address address;

public:
    Client(int id = 0, const std::string& name = "",
        const std::string& phoneNumber = "", const std::string& email = "",
        const Address& address = Address());

    void setAddress(const Address& newAddress);

    int getId() const;
    std::string getName() const;
    std::string getPhoneNumber() const;
    std::string getEmail() const;
    Address getAddress() const;
};