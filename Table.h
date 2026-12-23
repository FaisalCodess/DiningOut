// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef TABLE_H
#define TABLE_H

#include <iostream>
#include "Menu.h"
#include "Money.h"

using namespace std;

// No dynamic memory, so the compiler constructor, copy and destructor are enough.
// The members start with the values below. Restaurant sets the number and seats.
class Table {
private:
    static const int MAX_ITEMS = 50; // Same as the biggest menu

    int number = 0;
    int seats = 0;                  // 4 or 6
    int groupSize = 0;              // 0 means free
    int quantities[MAX_ITEMS] = {}; // Indexed by menu position
    bool used = false;              // true if any group sat here tonight
    int groupsSeated = 0;
    int guestsServed = 0;           // Counted after payment only
    Money revenue;

public:
    Table() = default; // Needed for the array in Restaurant

    bool setTable(int n, int s);                 // false if n or s < 1
    bool seatGroup(int size);                    // false if busy or too big
    bool addToOrder(int position, int quantity); // Stock is checked in Restaurant
    bool completePayment(const Money &paid);     // Clears the order and frees the table

    int getNumber() const;
    int getSeats() const;
    int getGroupSize() const;
    int getQuantity(int position) const; // 0 if position is wrong
    bool isAvailable() const;
    bool canSeat(int size) const;
    bool wasUsed() const;
    int getGroupsSeated() const;
    int getGuestsServed() const;
    Money getRevenue() const;
    Money calculateSubtotal(const Menu &menu) const; // Normal price rule

    static int getMaxItems();

    void print() const;
};

bool Table::setTable(int n, int s) {
    if (n < 1 || s < 1)
        return false;
    number = n;
    seats = s;
    return true;
}

bool Table::seatGroup(int size) {
    if (!canSeat(size))
        return false;
    groupSize = size;
    used = true;
    groupsSeated++;
    return true;
}

bool Table::addToOrder(int position, int quantity) {
    if (isAvailable() || position < 0 || position >= MAX_ITEMS || quantity < 1)
        return false;
    quantities[position] += quantity;
    return true;
}

bool Table::completePayment(const Money &paid) {
    if (isAvailable())
        return false;

    guestsServed += groupSize;
    revenue = revenue.add(paid);
    groupSize = 0;
    for (int i = 0; i < MAX_ITEMS; i++)
        quantities[i] = 0;
    return true;
}

int Table::getNumber() const {
    return number;
}

int Table::getSeats() const {
    return seats;
}

int Table::getGroupSize() const {
    return groupSize;
}

int Table::getQuantity(int position) const {
    if (position < 0 || position >= MAX_ITEMS)
        return 0;
    return quantities[position];
}

bool Table::isAvailable() const {
    return groupSize == 0;
}

bool Table::canSeat(int size) const {
    return isAvailable() && size >= 1 && size <= seats;
}

bool Table::wasUsed() const {
    return used;
}

int Table::getGroupsSeated() const {
    return groupsSeated;
}

int Table::getGuestsServed() const {
    return guestsServed;
}

Money Table::getRevenue() const {
    return revenue;
}

Money Table::calculateSubtotal(const Menu &menu) const {
    Money subtotal;
    for (int i = 0; i < menu.getCount() && i < MAX_ITEMS; i++)
        if (quantities[i] > 0)
            subtotal = subtotal.add(menu.getItem(i)->priceFor(quantities[i]));
    return subtotal;
}

int Table::getMaxItems() {
    return MAX_ITEMS;
}

void Table::print() const {
    cout << "Table " << number << " (" << seats << " seats): ";
    if (isAvailable())
        cout << "free";
    else
        cout << "group of " << groupSize;
}

#endif
