#pragma once
#include "Order.h"
#include "Client.h"
#include "Courier.h"
#include "Warehouse.h"
#include "Tariff.h"
#include <vector>
#include <memory>
#include <map>
#include "utils.h"
class DeliverySystem {
private:
    std::vector<Order*> allOrders;
    std::vector<Client*> allClients;
    std::vector<Courier*> allCouriers;
    std::vector<Warehouse*> allWarehouses;
    std::vector<Tariff*> availableTariffs;

    int nextClientId;
    int nextCourierId;
    int nextWarehouseId;
    int nextOrderNumber;

    std::string generateTrackingNumber();

public:
    DeliverySystem();
    ~DeliverySystem();

    Order* createOrder(int senderId, int receiverId, const Address& fromAddress,
        const Address& toAddress, const Parcel& parcel, int tariffIndex);

    Client* addClient(const std::string& name, const std::string& phone,
        const std::string& email, const Address& address);

    Courier* addCourier(const std::string& name, const std::string& phone,
        const std::string& vehicleType, const std::string& vehicleDetails);

    Warehouse* addWarehouse(const Address& address, const std::string& phone);

    Order* findOrderByTrackingNumber(const std::string& trackingNumber) const;
    Client* findClientById(int id) const;
    Courier* findCourierById(int id) const;
    Warehouse* findWarehouseById(int id) const;

    bool assignCourierToOrder(const std::string& trackingNumber, int courierId);
    bool updateOrderStatus(const std::string& trackingNumber, OrderStatus newStatus);
    bool assignOrderToWarehouse(const std::string& trackingNumber, int warehouseId);

    void displayAllOrdersTable() const;
    void displayAllClientsTable() const;
    void generateFinancialReport() const;

    std::vector<Order*> getAllOrders() const;
    std::vector<Client*> getAllClients() const;
    std::vector<Courier*> getAllCouriers() const;
    std::vector<Warehouse*> getAllWarehouses() const;
    std::vector<Tariff*> getAvailableTariffs() const;

    bool isValidClientId(int id) const;
    bool isValidCourierId(int id) const;
    bool isValidWarehouseId(int id) const;
    bool isValidTariffIndex(int index) const;

    void initializeSampleData();
};