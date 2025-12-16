#pragma once
#include "Client.h"
#include "Address.h"
#include "Parcel.h"
#include "Courier.h"
#include "Warehouse.h"
#include "Tariff.h"
#include "DateTime.h"
#include <string>
#include <vector>

enum class OrderStatus {
    CREATED,
    ACCEPTED,
    AT_WAREHOUSE,
    IN_TRANSIT,
    OUT_FOR_DELIVERY,
    DELIVERED,
    CANCELLED
};

class Order {
private:
    std::string trackingNumber;
    Client* sender;
    Client* receiver;
    Address fromAddress;
    Address toAddress;
    Parcel parcel;
    OrderStatus status;
    std::vector<std::pair<OrderStatus, DateTime>> statusHistory;
    Courier* assignedCourier;
    Warehouse* currentWarehouse;
    Tariff* chosenTariff;
    double finalCost;
    DateTime creationDate;

public:
    Order(const std::string& trackingNumber, Client* sender, Client* receiver,
        const Address& fromAddress, const Address& toAddress, const Parcel& parcel,
        Tariff* tariff);

    void updateStatus(OrderStatus newStatus);
    bool assignCourier(Courier* courier);
    void calculateFinalCost();

    std::string getTrackingNumber() const;
    Client* getSender() const;
    Client* getReceiver() const;
    Address getFromAddress() const;
    Address getToAddress() const;
    Parcel getParcel() const;
    OrderStatus getStatus() const;
    std::vector<std::pair<OrderStatus, DateTime>> getStatusHistory() const;
    Courier* getAssignedCourier() const;
    Warehouse* getCurrentWarehouse() const;
    void setCurrentWarehouse(Warehouse* warehouse);
    Tariff* getChosenTariff() const;
    double getFinalCost() const;
    DateTime getCreationDate() const;

    void display() const;
    std::string statusToString(OrderStatus status) const;

    bool canUpdateStatus(OrderStatus newStatus) const;
};