#include "Warehouse.h"
#include "Order.h"

Warehouse::Warehouse(int id, const Address& address, const std::string& phoneNumber)
    : id(id), address(address), phoneNumber(phoneNumber) {
}

void Warehouse::receiveOrder(Order* order) {
    storedOrders.push_back(order);
}

int Warehouse::getId() const { return id; }
Address Warehouse::getAddress() const { return address; }
std::string Warehouse::getPhoneNumber() const { return phoneNumber; }