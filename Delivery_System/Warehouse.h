#pragma once
#include "Address.h"
#include <vector>

class Order;

class Warehouse {
private:
    int id;
    Address address;
    std::string phoneNumber;
    std::vector<Order*> storedOrders;

public:
    Warehouse(int id = 0, const Address& address = Address(),
        const std::string& phoneNumber = "");

    void receiveOrder(Order* order);

    int getId() const;
    Address getAddress() const;
    std::string getPhoneNumber() const;
};