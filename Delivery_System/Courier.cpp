#include "Courier.h"
#include "Order.h"
#include "utils.h"
#include <iomanip>

Courier::Courier(int id, const std::string& name,
    const std::string& phoneNumber, const std::string& vehicleType,
    const std::string& vehicleDetails)
    : id(id), name(name), phoneNumber(phoneNumber), vehicleType(vehicleType),
    vehicleDetails(vehicleDetails), status(CourierStatus::AVAILABLE) {
}

bool Courier::assignOrder(Order* order) {
    if (status == CourierStatus::BUSY && currentOrders.size() >= 3) {
        return false;
    }

    currentOrders.push_back(order);
    if (currentOrders.size() >= 2) {
        status = CourierStatus::BUSY;
    }
    return true;
}

void Courier::completeOrder(Order* order) {
    for (auto it = currentOrders.begin(); it != currentOrders.end(); ++it) {
        if (*it == order) {
            currentOrders.erase(it);
            break;
        }
    }

    if (currentOrders.empty()) {
        status = CourierStatus::AVAILABLE;
    }
}

int Courier::getId() const { return id; }
std::string Courier::getName() const { return name; }
std::string Courier::getPhoneNumber() const { return phoneNumber; }
std::string Courier::getVehicleType() const { return vehicleType; }
std::string Courier::getVehicleDetails() const { return vehicleDetails; }
CourierStatus Courier::getStatus() const { return status; }
std::vector<Order*> Courier::getCurrentOrders() const { return currentOrders; }