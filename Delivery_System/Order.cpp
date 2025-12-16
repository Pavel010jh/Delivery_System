#include "Order.h"
#include "utils.h"
#include <iomanip>

Order::Order(const std::string& trackingNumber, Client* sender, Client* receiver,
    const Address& fromAddress, const Address& toAddress, const Parcel& parcel,
    Tariff* tariff)
    : trackingNumber(trackingNumber), sender(sender), receiver(receiver),
    fromAddress(fromAddress), toAddress(toAddress), parcel(parcel),
    status(OrderStatus::CREATED), assignedCourier(nullptr),
    currentWarehouse(nullptr), chosenTariff(tariff), finalCost(0.0),
    creationDate(DateTime::now()) {

    updateStatus(OrderStatus::CREATED);
    calculateFinalCost();
}

void Order::updateStatus(OrderStatus newStatus) {
    if (canUpdateStatus(newStatus)) {
        status = newStatus;
        statusHistory.push_back(std::make_pair(newStatus, DateTime::now()));

        if ((newStatus == OrderStatus::DELIVERED || newStatus == OrderStatus::CANCELLED)
            && assignedCourier) {
            assignedCourier->completeOrder(this);
            assignedCourier = nullptr;
        }
    }
}

bool Order::assignCourier(Courier* courier) {
    if (courier && courier->assignOrder(this)) {
        assignedCourier = courier;
        if (status == OrderStatus::CREATED || status == OrderStatus::ACCEPTED) {
            updateStatus(OrderStatus::OUT_FOR_DELIVERY);
        }
        return true;
    }
    return false;
}

void Order::calculateFinalCost() {
    if (chosenTariff) {
        finalCost = chosenTariff->calculateCost(parcel.getEstimatedValue());
    }
}

std::string Order::getTrackingNumber() const { return trackingNumber; }
Client* Order::getSender() const { return sender; }
Client* Order::getReceiver() const { return receiver; }
Address Order::getFromAddress() const { return fromAddress; }
Address Order::getToAddress() const { return toAddress; }
Parcel Order::getParcel() const { return parcel; }
OrderStatus Order::getStatus() const { return status; }
std::vector<std::pair<OrderStatus, DateTime>> Order::getStatusHistory() const { return statusHistory; }
Courier* Order::getAssignedCourier() const { return assignedCourier; }
Warehouse* Order::getCurrentWarehouse() const { return currentWarehouse; }
void Order::setCurrentWarehouse(Warehouse* warehouse) {
    currentWarehouse = warehouse;
    if (warehouse) {
        updateStatus(OrderStatus::AT_WAREHOUSE);
    }
}
Tariff* Order::getChosenTariff() const { return chosenTariff; }
double Order::getFinalCost() const { return finalCost; }
DateTime Order::getCreationDate() const { return creationDate; }

void Order::display() const {
    using namespace TableFormatter;

    printHeader("ИНФОРМАЦИЯ О ЗАКАЗЕ #" + trackingNumber, 67);

    std::cout << std::left << std::fixed << std::setprecision(2);

    std::cout << "+-----------------------------------------------------------------+\n";
    std::cout << "| Трек-номер:      " << std::setw(47) << trackingNumber << "|\n";
    std::cout << "| Статус:          " << std::setw(47) << statusToString(status) << "|\n";
    std::cout << "| Дата создания:   " << std::setw(47) << creationDate.toString() << "|\n";
    std::cout << "| Стоимость:       " << std::setw(47) << std::to_string(finalCost) + " руб." << "|\n";
    std::cout << "+-----------------------------------------------------------------+\n";

    std::cout << "| Отправитель:     " << std::setw(47) <<
        (sender ? sender->getName() + " (" + sender->getPhoneNumber() + ")" : "N/A") << "|\n";
    std::cout << "| Получатель:      " << std::setw(47) <<
        (receiver ? receiver->getName() + " (" + receiver->getPhoneNumber() + ")" : "N/A") << "|\n";
    std::cout << "+-----------------------------------------------------------------+\n";

    std::cout << "| Адрес отправления:  " << std::setw(44) << fromAddress.getFullAddress() << "|\n";
    std::cout << "| Адрес назначения:   " << std::setw(44) << toAddress.getFullAddress() << "|\n";
    std::cout << "+-----------------------------------------------------------------+\n";

    std::cout << "| Тариф:           " << std::setw(47) <<
        (chosenTariff ? chosenTariff->getName() : "N/A") << "|\n";
    std::cout << "| Курьер:          " << std::setw(47) <<
        (assignedCourier ? assignedCourier->getName() + " (" + assignedCourier->getPhoneNumber() + ")" : "Не назначен") << "|\n";
    std::cout << "| Склад:           " << std::setw(47) <<
        (currentWarehouse ? "Склад #" + std::to_string(currentWarehouse->getId()) : "Не назначен") << "|\n";
    std::cout << "+-----------------------------------------------------------------+\n";

    parcel.display();
}

std::string Order::statusToString(OrderStatus status) const {
    switch (status) {
    case OrderStatus::CREATED: return "[Создан]";
    case OrderStatus::ACCEPTED: return "[Принят]";
    case OrderStatus::AT_WAREHOUSE: return "[На складе]";
    case OrderStatus::IN_TRANSIT: return "[В пути]";
    case OrderStatus::OUT_FOR_DELIVERY: return "[У курьера]";
    case OrderStatus::DELIVERED: return "[Доставлен]";
    case OrderStatus::CANCELLED: return "[Отменен]";
    default: return "[Неизвестно]";
    }
}

bool Order::canUpdateStatus(OrderStatus newStatus) const {
    if (status == OrderStatus::DELIVERED || status == OrderStatus::CANCELLED) {
        return false;
    }

    if (newStatus == OrderStatus::OUT_FOR_DELIVERY && !assignedCourier) {
        return false;
    }

    return true;
}