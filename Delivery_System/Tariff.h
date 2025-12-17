#pragma once
#include <string>
#include <iostream>

class Tariff {
protected:
    std::string name;
    double deliveryPrice;  

public:
    Tariff(const std::string& name = "", double deliveryPrice = 0.0);
    virtual ~Tariff() = default;

    virtual double calculateCost(double value) const;

    std::string getName() const;
    double getDeliveryPrice() const;

    virtual void display() const;
};

class StandardTariff : public Tariff {
public:
    StandardTariff();
};

class ExpressTariff : public Tariff {
public:
    ExpressTariff();
    void display() const override;
};

class EconomyTariff : public Tariff {
public:
    EconomyTariff();
};