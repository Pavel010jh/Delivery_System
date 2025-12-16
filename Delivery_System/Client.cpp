#include "Client.h"
#include "Order.h"
#include "utils.h"
#include <iomanip>

Client::Client(int id, const std::string& name,
    const std::string& phoneNumber, const std::string& email,
    const Address& address)
    : id(id), name(name), phoneNumber(phoneNumber), email(email), address(address) {
}

void Client::setAddress(const Address& newAddress) {
    address = newAddress;
}

int Client::getId() const { return id; }
std::string Client::getName() const { return name; }
std::string Client::getPhoneNumber() const { return phoneNumber; }
std::string Client::getEmail() const { return email; }
Address Client::getAddress() const { return address; }
