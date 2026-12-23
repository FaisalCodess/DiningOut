// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef DESSERT_H
#define DESSERT_H

#include <iostream>
#include <string>
#include "MenuItem.h"
#include "Rating.h"
#include "Money.h"

using namespace std;

// A menu item that can be rated. Every third portion is free.
class Dessert : public MenuItem, public Rating {
private:
    bool hasNuts;

    static const int FREE_EVERY; // 3

public:
    Dessert(string itemName = "Unnamed", const Money &itemPrice = Money(),
            int itemStock = 0, string itemDescription = "No description",
            bool nuts = false);
    Dessert(const Dessert &d);

    void setHasNuts(bool n);

    bool getHasNuts() const;

    // Replaces MenuItem::priceFor, and uses it for the paid portions
    Money priceFor(int quantity) const; // Every 3rd one is free

    static int getFreeEvery();

    void print() const; // Shared details first, then its own

    ~Dessert();
};

const int Dessert::FREE_EVERY = 3;

Dessert::Dessert(string itemName, const Money &itemPrice, int itemStock,
                 string itemDescription, bool nuts)
    : MenuItem(itemName, itemPrice, itemStock, itemDescription), Rating(),
      hasNuts(nuts)
{
    cout << "[create] Dessert" << endl;
}

Dessert::Dessert(const Dessert &d)
    : MenuItem(d), Rating(d), hasNuts(d.hasNuts)
{
    cout << "[create] Dessert (copy)" << endl;
}

void Dessert::setHasNuts(bool n) {
    hasNuts = n;
}

bool Dessert::getHasNuts() const {
    return hasNuts;
}

Money Dessert::priceFor(int quantity) const {
    if (quantity < 1)
        return Money();
    int freePortions = quantity / FREE_EVERY;
    return MenuItem::priceFor(quantity - freePortions);
}

int Dessert::getFreeEvery() {
    return FREE_EVERY;
}

void Dessert::print() const {
    MenuItem::print();
    if (hasNuts)
        cout << " | contains nuts";
    else
        cout << " | no nuts";
}

Dessert::~Dessert() {
    cout << "[destroy] Dessert" << endl;
}

#endif
