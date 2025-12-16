#include "DeliverySystem.h"
#include "utils.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <map>

DeliverySystem::DeliverySystem()
    : nextClientId(1), nextCourierId(1), nextWarehouseId(1), nextOrderNumber(1) {

    availableTariffs.push_back(new StandardTariff());
    availableTariffs.push_back(new ExpressTariff());
    availableTariffs.push_back(new EconomyTariff());
}

DeliverySystem::~DeliverySystem() {
    for (auto order : allOrders) delete order;
    for (auto client : allClients) delete client;
    for (auto courier : allCouriers) delete courier;
    for (auto warehouse : allWarehouses) delete warehouse;
    for (auto tariff : availableTariffs) delete tariff;
}

std::string DeliverySystem::generateTrackingNumber() {
    std::stringstream ss;
    ss << "ORD" << std::setw(6) << std::setfill('0') << nextOrderNumber++;
    return ss.str();
}

Client* DeliverySystem::findClientById(int id) const {
    for (auto client : allClients) {
        if (client->getId() == id) return client;
    }
    return nullptr;
}

Courier* DeliverySystem::findCourierById(int id) const {
    for (auto courier : allCouriers) {
        if (courier->getId() == id) return courier;
    }
    return nullptr;
}

Warehouse* DeliverySystem::findWarehouseById(int id) const {
    for (auto warehouse : allWarehouses) {
        if (warehouse->getId() == id) return warehouse;
    }
    return nullptr;
}

Order* DeliverySystem::findOrderByTrackingNumber(const std::string& trackingNumber) const {
    for (auto order : allOrders) {
        if (order->getTrackingNumber() == trackingNumber) return order;
    }
    return nullptr;
}

Order* DeliverySystem::createOrder(int senderId, int receiverId, const Address& fromAddress,
    const Address& toAddress, const Parcel& parcel, int tariffIndex) {

    Client* sender = findClientById(senderId);
    Client* receiver = findClientById(receiverId);

    if (!sender || !receiver || tariffIndex < 0 || tariffIndex >= availableTariffs.size()) {
        return nullptr;
    }

    std::string trackingNumber = generateTrackingNumber();
    Tariff* tariff = availableTariffs[tariffIndex];

    Order* newOrder = new Order(trackingNumber, sender, receiver, fromAddress,
        toAddress, parcel, tariff);
    allOrders.push_back(newOrder);

    return newOrder;
}

Client* DeliverySystem::addClient(const std::string& name, const std::string& phone,
    const std::string& email, const Address& address) {
    Client* newClient = new Client(nextClientId++, name, phone, email, address);
    allClients.push_back(newClient);
    return newClient;
}

Courier* DeliverySystem::addCourier(const std::string& name, const std::string& phone,
    const std::string& vehicleType, const std::string& vehicleDetails) {
    Courier* newCourier = new Courier(nextCourierId++, name, phone, vehicleType, vehicleDetails);
    allCouriers.push_back(newCourier);
    return newCourier;
}

Warehouse* DeliverySystem::addWarehouse(const Address& address, const std::string& phone) {
    Warehouse* newWarehouse = new Warehouse(nextWarehouseId++, address, phone);
    allWarehouses.push_back(newWarehouse);
    return newWarehouse;
}

bool DeliverySystem::assignCourierToOrder(const std::string& trackingNumber, int courierId) {
    Order* order = findOrderByTrackingNumber(trackingNumber);
    Courier* courier = findCourierById(courierId);

    if (!order || !courier) {
        return false;
    }

    return order->assignCourier(courier);
}

bool DeliverySystem::updateOrderStatus(const std::string& trackingNumber, OrderStatus newStatus) {
    Order* order = findOrderByTrackingNumber(trackingNumber);
    if (!order) return false;

    if (order->canUpdateStatus(newStatus)) {
        order->updateStatus(newStatus);
        return true;
    }
    return false;
}

bool DeliverySystem::assignOrderToWarehouse(const std::string& trackingNumber, int warehouseId) {
    Order* order = findOrderByTrackingNumber(trackingNumber);
    Warehouse* warehouse = findWarehouseById(warehouseId);

    if (!order || !warehouse) {
        return false;
    }

    order->setCurrentWarehouse(warehouse);
    warehouse->receiveOrder(order);
    return true;
}

void DeliverySystem::displayAllOrdersTable() const {
    using namespace TableFormatter;

    if (allOrders.empty()) {
        std::cout << "\n" << centerText("ЗАКАЗОВ НЕТ", 80) << "\n";
        return;
    }

    printHeader("ВСЕ ЗАКАЗЫ (" + std::to_string(allOrders.size()) + ")", 134);

    std::cout << "+------------+--------------------------+--------------------------+------------+------------+------------+--------------------------+\n";
    std::cout << "| Трек-номер |        Отправитель       |        Получатель        |   Статус   |  Стоимость |    Дата    |          Курьер          |\n";
    std::cout << "+------------+--------------------------+--------------------------+------------+------------+------------+--------------------------+\n";

    for (const auto& order : allOrders) {
        std::cout << "| " << std::left << std::setw(11) << order->getTrackingNumber() << "| ";
        std::cout << std::setw(25) << order->getSender()->getName().substr(0, 31) << "| ";
        std::cout << std::setw(25) << order->getReceiver()->getName().substr(0, 31) << "| ";
        std::cout << std::setw(11) << order->statusToString(order->getStatus()) << "| ";
        std::cout << std::right << std::setw(10) << std::fixed << std::setprecision(2) << order->getFinalCost() << " | ";
        std::cout << std::left << std::setw(11) << order->getCreationDate().toString().substr(0, 10) << "| ";
        std::cout << std::setw(25) << (order->getAssignedCourier() ?
            order->getAssignedCourier()->getName().substr(0, 30) : "Не назначен") << "|\n";
    }

    std::cout << "+------------+--------------------------+--------------------------+------------+------------+------------+--------------------------+\n";
}

void DeliverySystem::displayAllClientsTable() const {
    using namespace TableFormatter;

    if (allClients.empty()) {
        std::cout << "\n" << centerText("КЛИЕНТОВ НЕТ", 80) << "\n";
        return;
    }

    printHeader("ВСЕ КЛИЕНТЫ (" + std::to_string(allClients.size()) + ")", 135);

    std::cout << "+-----+--------------------------------+----------------+------------------------------+----------------------------------------------+\n";
    std::cout << "| ID  |              ФИО               |    Телефон     |            Email             |                    Адрес                     |\n";
    std::cout << "+-----+--------------------------------+----------------+------------------------------+----------------------------------------------+\n";

    for (const auto& client : allClients) {
        std::cout << "| " << std::right << std::setw(3) << client->getId() << " | ";
        std::cout << std::left << std::setw(31) << client->getName().substr(0, 40) << "| ";
        std::cout << std::setw(15) << client->getPhoneNumber() << "| ";
        std::cout << std::setw(29) << client->getEmail().substr(0, 29) << "| ";
        std::cout << std::setw(45) << client->getAddress().getFullAddress().substr(0, 45) << "|\n";
    }

    std::cout << "+-----+--------------------------------+----------------+------------------------------+----------------------------------------------+\n";
}

void DeliverySystem::generateFinancialReport() const {
    using namespace TableFormatter;
    printHeader("ФИНАНСОВЫЙ ОТЧЕТ", 90);

    double totalRevenue = 0;
    std::map<OrderStatus, int> statusCount;
    std::map<std::string, double> tariffRevenue;

    for (auto order : allOrders) {
        totalRevenue += order->getFinalCost();
        statusCount[order->getStatus()]++;

        std::string tariffName = order->getChosenTariff() ? order->getChosenTariff()->getName() : "Неизвестно";
        tariffRevenue[tariffName] += order->getFinalCost();
    }

    std::cout << "\n" << centerText("ОБЩАЯ СТАТИСТИКА", 90) << "\n";
    std::cout << "+----------------------------------------------------------------------------------------+\n";
    std::cout << "| Всего заказов:        " << std::setw(65) << std::to_string(allOrders.size()) << "|\n";
    std::cout << "| Общая выручка:        " << std::setw(65) <<
        std::to_string((int)totalRevenue) + " руб." << "|\n";
    std::cout << "| Средний чек:          " << std::setw(65) <<
        (allOrders.empty() ? "0 руб." : std::to_string((int)(totalRevenue / allOrders.size())) + " руб.") << "|\n";
    std::cout << "+----------------------------------------------------------------------------------------+\n";

    if (!allOrders.empty()) {
        std::cout << "\n" << centerText("РАСПРЕДЕЛЕНИЕ ПО СТАТУСАМ", 90) << "\n";
        std::cout << "+-----------------------------------+------------+---------------------------------------+\n";
        std::cout << "|            Статус                 | Количество |            Процент                    |\n";
        std::cout << "+-----------------------------------+------------+---------------------------------------+\n";

        for (const auto& pair : statusCount) {
            Order* order = allOrders[0];
            double percentage = (pair.second * 100.0) / allOrders.size();
            std::string percentStr = std::to_string(percentage);
            if (percentStr.length() > 5) percentStr = percentStr.substr(0, 5);

            std::cout << "| " << std::left << std::setw(34) << order->statusToString(pair.first) << "| ";
            std::cout << std::right << std::setw(11) << pair.second << "| ";
            std::cout << std::left << std::setw(38) << percentStr + " %" << "|\n";
        }

        std::cout << "+-----------------------------------+------------+---------------------------------------+\n";
    }
}

std::vector<Order*> DeliverySystem::getAllOrders() const { return allOrders; }
std::vector<Client*> DeliverySystem::getAllClients() const { return allClients; }
std::vector<Courier*> DeliverySystem::getAllCouriers() const { return allCouriers; }
std::vector<Warehouse*> DeliverySystem::getAllWarehouses() const { return allWarehouses; }
std::vector<Tariff*> DeliverySystem::getAvailableTariffs() const { return availableTariffs; }

bool DeliverySystem::isValidClientId(int id) const {
    return findClientById(id) != nullptr;
}

bool DeliverySystem::isValidCourierId(int id) const {
    return findCourierById(id) != nullptr;
}

bool DeliverySystem::isValidWarehouseId(int id) const {
    return findWarehouseById(id) != nullptr;
}

bool DeliverySystem::isValidTariffIndex(int index) const {
    return index >= 0 && index < availableTariffs.size();
}

void DeliverySystem::initializeSampleData() {
    Client* client1 = addClient("Иванов Иван Иванович", "+79161234567", "ivanov@mail.ru",
        Address("ул. Ленина, д. 10", "Москва", "101000"));
    Client* client2 = addClient("Петров Петр Петрович", "+79167654321", "petrov@mail.ru",
        Address("пр. Мира, д. 25", "Москва", "101001"));
    Client* client3 = addClient("Сидорова Анна Сергеевна", "+79169998877", "sidorova@mail.ru",
        Address("ул. Пушкина, д. 15", "Санкт-Петербург", "190000"));
    Client* client4 = addClient("Козлова Мария Владимировна", "+79162223344", "kozlova@mail.ru",
        Address("ул. Садовая, д. 7", "Казань", "420000"));
    Client* client5 = addClient("Николаев Дмитрий Сергеевич", "+79165556677", "nikolaev@mail.ru",
        Address("пр. Победы, д. 30", "Екатеринбург", "620000"));

    Courier* courier1 = addCourier("Александров Алексей", "+79165554433", "Автомобиль", "Toyota Camry A123BC");
    Courier* courier2 = addCourier("Борисова Екатерина", "+79167778899", "Велосипед", "Stels Navigator");
    Courier* courier3 = addCourier("Васильев Денис", "+79161112233", "Автомобиль", "Kia Rio B456CD");
    Courier* courier4 = addCourier("Григорьева Ольга", "+79164445566", "Мотоцикл", "Yamaha YBR125");
    Courier* courier5 = addCourier("Дмитриев Игорь", "+79167779988", "Автомобиль", "Hyundai Solaris C789EF");
    Courier* courier6 = addCourier("Егорова Наталья", "+79168889900", "Велосипед", "Forward");
    Courier* courier7 = addCourier("Жуков Сергей", "+79169990011", "Автомобиль", "Lada Vesta D012GH");
    Courier* courier8 = addCourier("Зайцева Татьяна", "+79161223344", "Мотоцикл", "Honda CB400");
    Courier* courier9 = addCourier("Ильин Павел", "+79162334455", "Автомобиль", "Volkswagen Polo E345IJ");
    Courier* courier10 = addCourier("Кириллова Юлия", "+79163445566", "Велосипед", "Merida");
    Courier* courier11 = addCourier("Лебедев Андрей", "+79164556677", "Автомобиль", "Skoda Octavia F678KL");
    Courier* courier12 = addCourier("Михайлова Светлана", "+79165667788", "Мотоцикл", "Suzuki GSX-R");
    Courier* courier13 = addCourier("Никитин Артем", "+79166778899", "Автомобиль", "Renault Logan G901MN");
    Courier* courier14 = addCourier("Орлова Елена", "+79167889900", "Велосипед", "Scott");
    Courier* courier15 = addCourier("Павлов Роман", "+79168990011", "Автомобиль", "Ford Focus H234OP");
    Courier* courier16 = addCourier("Романова Анастасия", "+79169001122", "Мотоцикл", "Kawasaki Ninja");
    Courier* courier17 = addCourier("Сергеев Виктор", "+79160112233", "Автомобиль", "Mazda 3 I567QR");
    Courier* courier18 = addCourier("Тихонова Ирина", "+79161223344", "Велосипед", "Trek");
    Courier* courier19 = addCourier("Федоров Максим", "+79162334455", "Автомобиль", "BMW 3 Series J890ST");
    Courier* courier20 = addCourier("Яковлева Виктория", "+79163445566", "Мотоцикл", "Ducati Monster");

    Warehouse* warehouse1 = addWarehouse(Address("ул. Транспортная, д. 5", "Москва", "101005"), "+74951234567");
    Warehouse* warehouse2 = addWarehouse(Address("пр. Ветеранов, д. 100", "Санкт-Петербург", "190100"), "+78122456789");
    Warehouse* warehouse3 = addWarehouse(Address("ул. Промышленная, д. 15", "Казань", "420015"), "+78431234567");
    Warehouse* warehouse4 = addWarehouse(Address("ул. Заводская, д. 20", "Екатеринбург", "620020"), "+73431234567");
    Warehouse* warehouse5 = addWarehouse(Address("пр. Ленинградский, д. 50", "Новосибирск", "630050"), "+73831234567");
    Warehouse* warehouse6 = addWarehouse(Address("ул. Складская, д. 8", "Краснодар", "350008"), "+78611234567");
    Warehouse* warehouse7 = addWarehouse(Address("пр. Южный, д. 33", "Ростов-на-Дону", "344033"), "+78631234567");
    Warehouse* warehouse8 = addWarehouse(Address("ул. Северная, д. 12", "Волгоград", "400012"), "+78441234567");
    Warehouse* warehouse9 = addWarehouse(Address("пр. Центральный, д. 77", "Самара", "443077"), "+84661234567");
    Warehouse* warehouse10 = addWarehouse(Address("ул. Восточная, д. 45", "Челябинск", "454045"), "+73511234567");

    Parcel parcel1("Ноутбук Apple MacBook Pro", 150000);
    Parcel parcel2("Книги по программированию", 5000);
    Parcel parcel3("Зимняя одежда", 12000);

    createOrder(1, 2, client1->getAddress(), client2->getAddress(), parcel1, 0);
    createOrder(2, 3, client2->getAddress(), client3->getAddress(), parcel2, 1);
    createOrder(3, 1, client3->getAddress(), client1->getAddress(), parcel3, 2);

    Order* order1 = findOrderByTrackingNumber("ORD000001");
    Order* order2 = findOrderByTrackingNumber("ORD000002");

    if (order1 && courier1) {
        order1->assignCourier(courier1);
        order1->updateStatus(OrderStatus::OUT_FOR_DELIVERY);
    }

    if (order2 && warehouse1) {
        order2->setCurrentWarehouse(warehouse1);
        order2->updateStatus(OrderStatus::AT_WAREHOUSE);
    }

    std::cout << "\n" << TableFormatter::centerText("ТЕСТОВЫЕ ДАННЫЕ ЗАГРУЖЕНЫ", 80) << "\n";
    std::cout << "+------------------------------------------------------------------------+\n";
    std::cout << "| Создано: 3 клиентов, 2 курьера, 1 склад, 2 заказа                      |\n";
    std::cout << "+------------------------------------------------------------------------+\n";
}