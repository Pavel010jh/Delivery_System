#pragma once
#include <string>
#include <vector>

class Order;

enum class CourierStatus { AVAILABLE, BUSY };

class Courier {
private:
    int id;
    std::string name;
    std::string phoneNumber;
    std::string vehicleType;
    std::string vehicleDetails;
    CourierStatus status;
    std::vector<Order*> currentOrders;

public:
    Courier(int id = 0, const std::string& name = "",
        const std::string& phoneNumber = "", const std::string& vehicleType = "",
        const std::string& vehicleDetails = "");

    bool assignOrder(Order* order);
    void completeOrder(Order* order);

    int getId() const;
    std::string getName() const;
    std::string getPhoneNumber() const;
    std::string getVehicleType() const;
    std::string getVehicleDetails() const;
    CourierStatus getStatus() const;
    std::vector<Order*> getCurrentOrders() const;
};