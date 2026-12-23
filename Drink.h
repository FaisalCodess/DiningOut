// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef DRINK_H
#define DRINK_H

#include <iostream>
#include <string>
#include "MenuItem.h"
#include "Money.h"

using namespace std;

// A menu item with a cup size. Large drinks cost 0.500 JD more each.
class Drink : public MenuItem {
private:
    string cupSize; // small, medium or large
    bool isHot;

    static const int LARGE_EXTRA_FILS; // 500

public:
    Drink(string itemName = "Unnamed", const Money &itemPrice = Money(),
          int itemStock = 0, string itemDescription = "No description",
          string size = "medium", bool hot = false);
    Drink(const Drink &d);

    bool setCupSize(string s); // false if not small, medium or large
    void setIsHot(bool h);

    string getCupSize() const;
    bool getIsHot() const;

    // Replaces MenuItem::priceFor, and uses it for the base price
    Money priceFor(int quantity) const; // +0.500 JD per large drink

    static int getLargeExtraFils();

    void print() const; // Shared details first, then its own

    ~Drink();
};

const int Drink::LARGE_EXTRA_FILS = 500;

Drink::Drink(string itemName, const Money &itemPrice, int itemStock,
             string itemDescription, string size, bool hot)
    : MenuItem(itemName, itemPrice, itemStock, itemDescription),
      cupSize("medium"), isHot(hot)
{
    setCupSize(size);
    cout << "[create] Drink" << endl;
}

Drink::Drink(const Drink &d)
    : MenuItem(d), cupSize(d.cupSize), isHot(d.isHot)
{
    cout << "[create] Drink (copy)" << endl;
}

bool Drink::setCupSize(string s) {
    if (s != "small" && s != "medium" && s != "large")
        return false;
    cupSize = s;
    return true;
}

void Drink::setIsHot(bool h) {
    isHot = h;
}

string Drink::getCupSize() const {
    return cupSize;
}

bool Drink::getIsHot() const {
    return isHot;
}

Money Drink::priceFor(int quantity) const {
    Money total = MenuItem::priceFor(quantity);
    if (cupSize == "large" && quantity > 0)
        total = total.add(Money(0, LARGE_EXTRA_FILS * quantity));
    return total;
}

int Drink::getLargeExtraFils() {
    return LARGE_EXTRA_FILS;
}

void Drink::print() const {
    MenuItem::print();
    cout << " | " << cupSize << ", ";
    if (isHot)
        cout << "hot";
    else
        cout << "cold";
}

Drink::~Drink() {
    cout << "[destroy] Drink" << endl;
}

#endif
