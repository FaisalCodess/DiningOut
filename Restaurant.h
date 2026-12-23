// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <iostream>
#include "Menu.h"
#include "Table.h"
#include "MenuItem.h"
#include "Money.h"
#include "Paying.h"

using namespace std;

class NightReport;

// Restaurant owns its Menu and its 20 Tables (composition), they live and die with it.
// The menu items are not owned. They are made before the restaurant and must
// stay alive until it is destroyed.
// No assignment: the const house special pointer stops the compiler from making one.
class Restaurant {
private:
    static const int TABLE_COUNT = 20;
    static const int MAX_PAYERS = 6; // Biggest group

    Menu menu;
    Table tables[TABLE_COUNT];    // Tables 1-12 have 4 seats, 13-20 have 6
    MenuItem *const houseSpecial; // Chosen in the constructor, never changes
    bool open;                    // Menu is fixed after opening

    bool isValidTable(int tableNumber) const;

    friend class NightReport; // So the tables stay private

public:
    // The special is added to the menu first, so it takes position 0
    Restaurant(int menuCapacity, MenuItem &special);

    bool addMenuItem(MenuItem &item); // false if open, full or code already exists
    bool openForService();            // false if already open

    bool seatGroup(int groupSize, int &tableNumber);  // false if no table fits
    bool seatGroupAt(int tableNumber, int groupSize); // false if busy or too small
    bool placeOrder(int tableNumber, int position, int quantity); // false if not enough stock

    bool getSubtotal(int tableNumber, Money &subtotal) const; // false if table is free
    bool getTotal(int tableNumber, Money &total, int tipPercent = 0) const;
    // Table stays busy. payers is 1 to the group size.
    bool printBill(int tableNumber, int tipPercent = 0, int payers = 1) const;
    bool payInFull(int tableNumber, int tipPercent = 0);
    bool paySplit(int tableNumber, int payers, int tipPercent = 0);

    bool isOpen() const;
    const MenuItem &getHouseSpecial() const; // Read only
    int getHouseSpecialPosition() const;
    const Menu &getMenu() const;
    bool isTableOccupied(int tableNumber) const;
    int getTableSeats(int tableNumber) const;                   // 0 if wrong table
    int getOrderQuantity(int tableNumber, int position) const;  // 0 if wrong table

    static int getTableCount();

    ~Restaurant();
};

Restaurant::Restaurant(int menuCapacity, MenuItem &special)
    : menu(menuCapacity), houseSpecial(&special), open(false)
{
    for (int i = 0; i < TABLE_COUNT; i++) {
        if (i < 12)
            tables[i].setTable(i + 1, 4);
        else
            tables[i].setTable(i + 1, 6);
    }

    menu.addItem(special);
    cout << "[create] Restaurant (" << TABLE_COUNT << " tables)" << endl;
}

bool Restaurant::isValidTable(int tableNumber) const {
    return tableNumber >= 1 && tableNumber <= TABLE_COUNT;
}

bool Restaurant::addMenuItem(MenuItem &item) {
    if (open)
        return false;
    return menu.addItem(item);
}

bool Restaurant::openForService() {
    if (open)
        return false;
    open = true;
    return true;
}

bool Restaurant::seatGroup(int groupSize, int &tableNumber) {
    if (!open || groupSize < 1)
        return false;

    for (int i = 0; i < TABLE_COUNT; i++) {
        if (tables[i].canSeat(groupSize)) {
            tables[i].seatGroup(groupSize);
            tableNumber = tables[i].getNumber();
            return true;
        }
    }
    return false;
}

bool Restaurant::seatGroupAt(int tableNumber, int groupSize) {
    if (!open || !isValidTable(tableNumber))
        return false;
    return tables[tableNumber - 1].seatGroup(groupSize);
}

bool Restaurant::placeOrder(int tableNumber, int position, int quantity) {
    if (!open || !isValidTable(tableNumber) || quantity < 1)
        return false;

    MenuItem *item = menu.getItem(position);
    if (item == nullptr)
        return false;
    if (tables[tableNumber - 1].isAvailable())
        return false;
    if (!item->hasStock(quantity))
        return false;

    // Everything is checked, so both changes happen together
    tables[tableNumber - 1].addToOrder(position, quantity);
    item->takePortions(quantity);
    return true;
}

bool Restaurant::getSubtotal(int tableNumber, Money &subtotal) const {
    if (!isValidTable(tableNumber) || tables[tableNumber - 1].isAvailable())
        return false;
    subtotal = tables[tableNumber - 1].calculateSubtotal(menu);
    return true;
}

bool Restaurant::getTotal(int tableNumber, Money &total, int tipPercent) const {
    if (tipPercent < 0)
        return false;

    Money bill;
    if (!getSubtotal(tableNumber, bill))
        return false;
    addTip(bill, tipPercent);
    total = bill;
    return true;
}

bool Restaurant::printBill(int tableNumber, int tipPercent, int payers) const {
    Money subtotal;
    Money total;
    if (!getSubtotal(tableNumber, subtotal) || !getTotal(tableNumber, total, tipPercent))
        return false;

    const Table &table = tables[tableNumber - 1];
    if (payers < 1 || payers > table.getGroupSize() || payers > MAX_PAYERS)
        return false;

    cout << "Table " << tableNumber << " receipt" << endl;
    for (int i = 0; i < menu.getCount(); i++)
        printReceipt(*menu.getItem(i), table.getQuantity(i)); // Skips quantity 0

    cout << "  Subtotal: ";
    subtotal.print();
    cout << " | Tip (" << tipPercent << "%): ";
    total.subtract(subtotal).print();
    cout << " | Total: ";
    total.print();
    cout << endl;

    if (payers > 1) {
        Money shares[MAX_PAYERS];
        splitBill(total, payers, shares, MAX_PAYERS);

        cout << "  Payment: split equally among " << payers << " people." << endl;
        cout << "  Shares: ";
        for (int i = 0; i < payers; i++) {
            shares[i].print();
            if (i < payers - 1)
                cout << ", ";
        }
        cout << endl;
    }
    else {
        cout << "  Payment: one person pays the entire bill (not split)." << endl;
        cout << "  Amount due: ";
        total.print();
        cout << endl;
    }
    return true;
}

bool Restaurant::payInFull(int tableNumber, int tipPercent) {
    Money total;
    if (!getTotal(tableNumber, total, tipPercent))
        return false;
    return tables[tableNumber - 1].completePayment(total);
}

bool Restaurant::paySplit(int tableNumber, int payers, int tipPercent) {
    if (!isValidTable(tableNumber))
        return false;
    if (payers < 1 || payers > tables[tableNumber - 1].getGroupSize() || payers > MAX_PAYERS)
        return false;

    // The shares add up to the total, so the table receives the full total
    return payInFull(tableNumber, tipPercent);
}

bool Restaurant::isOpen() const {
    return open;
}

const MenuItem &Restaurant::getHouseSpecial() const {
    return *houseSpecial;
}

int Restaurant::getHouseSpecialPosition() const {
    return menu.findPosition(houseSpecial->getCode());
}

const Menu &Restaurant::getMenu() const {
    return menu;
}

bool Restaurant::isTableOccupied(int tableNumber) const {
    if (!isValidTable(tableNumber))
        return false;
    return !tables[tableNumber - 1].isAvailable();
}

int Restaurant::getTableSeats(int tableNumber) const {
    if (!isValidTable(tableNumber))
        return 0;
    return tables[tableNumber - 1].getSeats();
}

int Restaurant::getOrderQuantity(int tableNumber, int position) const {
    if (!isValidTable(tableNumber))
        return 0;
    return tables[tableNumber - 1].getQuantity(position);
}

int Restaurant::getTableCount() {
    return TABLE_COUNT;
}

Restaurant::~Restaurant() {
    cout << "[destroy] Restaurant" << endl;
}

#endif
