#include <iostream>
#include <iomanip>
#include <windows.h>
#include "DeliverySystem.h"
#include "utils.h"

class UserInterface {
private:
    DeliverySystem system;
    bool isAdminMode;

    void showMainMenu() {
        using namespace TableFormatter;
        printHeader("СИСТЕМА ДОСТАВКИ", 66);

        std::cout << "+----------------------------------------------------------------+\n";
        std::cout << "|                      ГЛАВНОЕ МЕНЮ                              |\n";
        std::cout << "+----------------------------------------------------------------+\n";
        std::cout << "| 1. Управление заказами                                         |\n";
        std::cout << "| 2. Клиенты                                                     |\n";
        std::cout << "| 3. Поиск заказа по трек-номеру                                 |\n";
        if (isAdminMode) {
            std::cout << "| 4. Финансовый отчет                                            |\n";
            std::cout << "| 5. Перейти в режим пользователя                                |\n";
        }
        else {
            std::cout << "| 4. Перейти в режим администратора                              |\n";
        }
        std::cout << "| 0. Выход                                                       |\n";
        std::cout << "+----------------------------------------------------------------+\n";
        std::cout << "Выберите пункт: ";
    }

public:
    UserInterface() : isAdminMode(false) {
        SetConsoleCP(1251);
        SetConsoleOutputCP(1251);
        system.initializeSampleData();
    }

    void run() {
        int choice;
        do {
            showMainMenu();
            int maxChoice = isAdminMode ? 5 : 4;
            choice = InputValidator::getInt("", 0, maxChoice);

            switch (choice) {
            case 1: manageOrders(); break;
            case 2: manageClients(); break;
            case 3: searchOrderByTracking(); break;
            case 4:
                if (isAdminMode) generateFinancialReport();
                else toggleMode();
                break;
            case 5: if (isAdminMode) toggleMode(); break;
            case 0: exitProgram(); break;
            }
        } while (choice != 0);
    }

private:
    void toggleMode() {
        isAdminMode = !isAdminMode;
        std::cout << "\n";
        if (isAdminMode) {
            std::cout << "РЕЖИМ АДМИНИСТРАТОРА АКТИВИРОВАН\n";
        }
        else {
            std::cout << "РЕЖИМ ПОЛЬЗОВАТЕЛЯ АКТИВИРОВАН\n";
        }
    }

    void exitProgram() {
        std::cout << "\n";
        std::cout << "+------------------------------------------------------------+\n";
        std::cout << "|                   Спасибо за использование!                |\n";
        std::cout << "|                  Программа завершает работу...             |\n";
        std::cout << "+------------------------------------------------------------+\n";
    }

    void manageOrders() {
        std::cout << "\n";
        std::cout << "==================================================================\n";
        std::cout << "                      УПРАВЛЕНИЕ ЗАКАЗАМИ                         \n";
        std::cout << "==================================================================\n";

        std::cout << "+----------------------------------------------------------------+\n";
        std::cout << "| 1. Создать новый заказ                                         |\n";
        std::cout << "| 2. Просмотреть все заказы                                      |\n";
        std::cout << "| 3. Просмотреть детали заказа                                   |\n";
        if (isAdminMode) {
            std::cout << "| 4. Обновить статус заказа                                      |\n";
            std::cout << "| 5. Назначить курьера                                           |\n";
            std::cout << "| 6. Назначить склад                                             |\n";
        }
        std::cout << "| 0. Назад                                                       |\n";
        std::cout << "+----------------------------------------------------------------+\n";

        int maxChoice = isAdminMode ? 6 : 3;
        int choice = InputValidator::getInt("Выберите пункт: ", 0, maxChoice);

        switch (choice) {
        case 1: createNewOrder(); break;
        case 2: displayAllOrders(); break;
        case 3: viewOrderDetails(); break;
        case 4: if (isAdminMode) updateOrderStatus(); break;
        case 5: if (isAdminMode) assignCourierToOrder(); break;
        case 6: if (isAdminMode) assignOrderToWarehouse(); break;
        case 0: return;
        }
    }

    void createNewOrder() {
        std::cout << "\n";
        std::cout << "=================================================================================================================================\n";
        std::cout << "                                                     СОЗДАНИЕ НОВОГО ЗАКАЗА                                                      \n";
        std::cout << "=================================================================================================================================\n";

        auto clients = system.getAllClients();
        if (clients.empty()) {
            std::cout << "\nНет клиентов в системе! Сначала добавьте клиентов через меню 'Клиенты'.\n";
            return;
        }

        std::cout << "\n                                                      СУЩЕСТВУЮЩИЕ КЛИЕНТЫ                                                     \n";
        system.displayAllClientsTable();

        int senderId;
        do {
            senderId = InputValidator::getInt("\nID отправителя: ");
            if (!system.isValidClientId(senderId)) {
                std::cout << "Ошибка: клиент с таким ID не существует!" << std::endl;
            }
        } while (!system.isValidClientId(senderId));

        int receiverId;
        do {
            receiverId = InputValidator::getInt("ID получателя: ");
            if (!system.isValidClientId(receiverId)) {
                std::cout << "Ошибка: клиент с таким ID не существует!" << std::endl;
            }
            else if (receiverId == senderId) {
                std::cout << "Ошибка: отправитель и получатель не могут быть одним человеком!" << std::endl;
            }
        } while (!system.isValidClientId(receiverId) || receiverId == senderId);

        Client* sender = system.findClientById(senderId);
        Client* receiver = system.findClientById(receiverId);

        Address fromAddress = sender->getAddress();
        Address toAddress = receiver->getAddress();

        std::cout << "\n------------------------ ДАННЫЕ ПОСЫЛКИ ------------------------\n";

        std::string description = InputValidator::getString("Описание посылки: ");
        double value = InputValidator::getDouble("Стоимость товара (руб.): ", 0, 1000000);

        auto tariffs = system.getAvailableTariffs();
        std::cout << "\n--------------- ДОСТУПНЫЕ ТАРИФЫ ---------------\n";

        for (size_t i = 0; i < tariffs.size(); i++) {
            std::cout << i << ". ";
            tariffs[i]->display();
            std::cout << "\n";
        }

        std::cout << "------------------------------------------------\n";

        int tariffIndex;
        do {
            tariffIndex = InputValidator::getInt("Выберите тариф: ", 0, tariffs.size() - 1);
        } while (!system.isValidTariffIndex(tariffIndex));

        // Простая посылка: только описание и стоимость
        Parcel parcel(description, value);
        Order* newOrder = system.createOrder(senderId, receiverId, fromAddress,
            toAddress, parcel, tariffIndex);

        if (newOrder) {
            std::cout << "\n                 ЗАКАЗ УСПЕШНО СОЗДАН!                    \n";
            std::cout << "+------------------------------------------------------------+\n";
            std::cout << "| Трек-номер: " << std::left << std::setw(47) << newOrder->getTrackingNumber() << "|\n";
            std::cout << "| Стоимость товара: " << std::left << std::setw(41) <<
                std::to_string((int)value) + " руб." << "|\n";
            std::cout << "| Стоимость доставки: " << std::setw(39) <<
                std::to_string((int)(newOrder->getFinalCost() - value)) + " руб." << "|\n";
            std::cout << "| ИТОГО: " << std::setw(53) <<
                std::to_string((int)newOrder->getFinalCost()) + " руб." << "|\n";
            std::cout << "+------------------------------------------------------------+\n";
        }
        else {
            std::cout << "\n            ОШИБКА ПРИ СОЗДАНИИ ЗАКАЗА!                   \n";
        }
    }

    Address inputAddress() {
        std::cout << "\nВведите адрес:\n";
        std::string street = InputValidator::getString("Улица, дом: ");
        std::string city = InputValidator::getString("Город: ");
        std::string postalCode = InputValidator::getString("Почтовый индекс: ");
        return Address(street, city, postalCode);
    }

    void displayAllOrders() {
        system.displayAllOrdersTable();
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
    }

    void updateOrderStatus() {
        std::string tracking = InputValidator::getString("Введите трек-номер заказа: ");
        Order* order = system.findOrderByTrackingNumber(tracking);

        if (!order) {
            std::cout << "Заказ не найден!" << std::endl;
            return;
        }

        std::cout << "\n";
        std::cout << "================================================\n";
        std::cout << "     ОБНОВЛЕНИЕ СТАТУСА ЗАКАЗА: " << tracking << "                   \n";
        std::cout << "================================================\n";

        std::cout << "Текущий статус: " << order->statusToString(order->getStatus()) << "\n\n";
        std::cout << "+---------------------------------------+\n";
        std::cout << "| 1. Принят                             |\n";
        std::cout << "| 2. На складе                          |\n";
        std::cout << "| 3. В пути                             |\n";
        std::cout << "| 4. У курьера                          |\n";
        std::cout << "| 5. Доставлен                          |\n";
        std::cout << "| 6. Отменен                            |\n";
        std::cout << "| 0. Назад                              |\n";
        std::cout << "+---------------------------------------+\n";

        int choice = InputValidator::getInt("Выберите новый статус: ", 0, 6);

        if (choice == 0) return;

        OrderStatus newStatus;
        switch (choice) {
        case 1: newStatus = OrderStatus::ACCEPTED; break;
        case 2: newStatus = OrderStatus::AT_WAREHOUSE; break;
        case 3: newStatus = OrderStatus::IN_TRANSIT; break;
        case 4: newStatus = OrderStatus::OUT_FOR_DELIVERY; break;
        case 5: newStatus = OrderStatus::DELIVERED; break;
        case 6: newStatus = OrderStatus::CANCELLED; break;
        default: return;
        }

        if (system.updateOrderStatus(tracking, newStatus)) {
            std::cout << "\n               СТАТУС УСПЕШНО ОБНОВЛЕН!                   \n";
        }
        else {
            std::cout << "\n            ОШИБКА ОБНОВЛЕНИЯ СТАТУСА!                   \n";
        }
    }

    void assignCourierToOrder() {
        std::string tracking = InputValidator::getString("Введите трек-номер заказа: ");
        Order* order = system.findOrderByTrackingNumber(tracking);

        if (!order) {
            std::cout << "Заказ не найден!" << std::endl;
            return;
        }

        auto couriers = system.getAllCouriers();
        bool foundAvailable = false;

        std::cout << "\n                      СВОБОДНЫЕ КУРЬЕРЫ                        \n";
        std::cout << "+-----+----------------------------------------+----------------+------------------+\n";
        std::cout << "| ID  |                  ФИО                   |    Телефон     |     Транспорт    |\n";
        std::cout << "+-----+----------------------------------------+----------------+------------------+\n";

        for (const auto& courier : couriers) {
            if (courier->getStatus() == CourierStatus::AVAILABLE) {
                std::cout << "| " << std::right << std::setw(3) << courier->getId() << " | ";
                std::cout << std::left << std::setw(39) << courier->getName().substr(0, 39) << "| ";
                std::cout << std::setw(15) << courier->getPhoneNumber() << "| ";
                std::cout << std::setw(17) << courier->getVehicleType().substr(0, 17) << "|\n";
                foundAvailable = true;
            }
        }
        std::cout << "+-----+----------------------------------------+----------------+------------------+\n";

        if (!foundAvailable) {
            std::cout << "Нет свободных курьеров!" << std::endl;
            return;
        }

        int courierId;
        do {
            courierId = InputValidator::getInt("\nID курьера: ");
            if (!system.isValidCourierId(courierId)) {
                std::cout << "Ошибка: курьер с таким ID не существует!" << std::endl;
            }
        } while (!system.isValidCourierId(courierId));

        if (system.assignCourierToOrder(tracking, courierId)) {
            std::cout << "\n               КУРЬЕР УСПЕШНО НАЗНАЧЕН!                   \n";
        }
        else {
            std::cout << "\n            ОШИБКА НАЗНАЧЕНИЯ КУРЬЕРА!                    \n";
        }
    }

    void assignOrderToWarehouse() {
        std::string tracking = InputValidator::getString("Введите трек-номер заказа: ");

        auto warehouses = system.getAllWarehouses();

        std::cout << "\n                      ДОСТУПНЫЕ СКЛАДЫ                         \n";
        std::cout << "+-----+----------------------------------------------------+----------------+\n";
        std::cout << "| ID  |                    Адрес                           |    Телефон     |\n";
        std::cout << "+-----+----------------------------------------------------+----------------+\n";

        for (const auto& warehouse : warehouses) {
            std::cout << "| " << std::right << std::setw(3) << warehouse->getId() << " | ";
            std::cout << std::left << std::setw(51) << warehouse->getAddress().getFullAddress().substr(0, 51) << "| ";
            std::cout << std::setw(15) << warehouse->getPhoneNumber() << "|\n";
        }
        std::cout << "+-----+----------------------------------------------------+----------------+\n";

        int warehouseId;
        do {
            warehouseId = InputValidator::getInt("\nID склада: ");
            if (!system.isValidWarehouseId(warehouseId)) {
                std::cout << "Ошибка: склад с таким ID не существует!" << std::endl;
            }
        } while (!system.isValidWarehouseId(warehouseId));

        if (system.assignOrderToWarehouse(tracking, warehouseId)) {
            std::cout << "\n               СКЛАД УСПЕШНО НАЗНАЧЕН!                    \n";
        }
        else {
            std::cout << "\n            ОШИБКА НАЗНАЧЕНИЯ СКЛАДА!                     \n";
        }
    }

    void viewOrderDetails() {
        std::string tracking = InputValidator::getString("Введите трек-номер заказа: ");
        Order* order = system.findOrderByTrackingNumber(tracking);

        if (order) {
            order->display();
            std::cout << "\nНажмите Enter для продолжения...";
            std::cin.get();
        }
        else {
            std::cout << "Заказ не найден!" << std::endl;
        }
    }

    void searchOrderByTracking() {
        std::string tracking = InputValidator::getString("Введите трек-номер заказа: ");
        Order* order = system.findOrderByTrackingNumber(tracking);

        if (order) {
            order->display();
            std::cout << "\nНажмите Enter для продолжения...";
            std::cin.get();
        }
        else {
            std::cout << "Заказ не найден!" << std::endl;
        }
    }

    void manageClients() {
        std::cout << "\n";
        std::cout << "======================================================================\n";
        std::cout << "                              КЛИЕНТЫ                                \n";
        std::cout << "======================================================================\n";

        std::cout << "+--------------------------------------------------------------------+\n";
        std::cout << "| 1. Просмотреть всех клиентов                                       |\n";
        std::cout << "| 2. Добавить нового клиента                                         |\n";
        std::cout << "| 0. Назад                                                           |\n";
        std::cout << "+--------------------------------------------------------------------+\n";

        int choice = InputValidator::getInt("Выберите пункт: ", 0, 2);

        switch (choice) {
        case 1: displayAllClients(); break;
        case 2: addNewClient(); break;
        case 0: return;
        }
    }

    void displayAllClients() {
        system.displayAllClientsTable();
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
    }

    void addNewClient() {
        std::cout << "\n";
        std::cout << "==============================================================\n";
        std::cout << "                   ДОБАВЛЕНИЕ НОВОГО КЛИЕНТА                  \n";
        std::cout << "==============================================================\n";

        std::string name = InputValidator::getString("ФИО: ");
        std::string phone = InputValidator::getString("Телефон: ");
        std::string email = InputValidator::getString("Email: ");

        std::cout << "\nВведите адрес клиента:\n";
        Address address = inputAddress();

        Client* newClient = system.addClient(name, phone, email, address);

        std::cout << "\n               КЛИЕНТ УСПЕШНО ДОБАВЛЕН!                     \n";
        std::cout << "+------------------------------------------------------------+\n";
        std::cout << "| ID клиента: " << std::left << std::setw(48) << std::to_string(newClient->getId()) << "|\n";
        std::cout << "+------------------------------------------------------------+\n";
    }

    void generateFinancialReport() {
        if (!isAdminMode) {
            std::cout << "\nТРЕБУЮТСЯ ПРАВА АДМИНИСТРАТОРА!\n";
            return;
        }

        system.generateFinancialReport();
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
    }
};

int main() {
    UserInterface ui;
    ui.run();
    return 0;
}