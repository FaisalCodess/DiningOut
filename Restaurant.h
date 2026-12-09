// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef RESTAURANT_H
#define RESTAURANT_H

#include "Menu.h"
#include "Table.h"
#include "Money.h"

using namespace std;

class NightReport;

class Restaurant {
private:
    Menu menu;
    Table tables[20];         // Tables 1-12 have 4 seats, 13-20 have 6
    int houseSpecialPosition; // -1 means not chosen yet
    bool open;

    static const int TABLE_COUNT; // 20, set in the .cpp

    friend class NightReport; // So the tables stay private

public:
    Restaurant(int menuCapacity = 50);
    Restaurant(const Restaurant &r);

    bool addMenuItem(MenuItem &item);
    bool setHouseSpecial(int code); // Can be chosen once only
    bool openForService();

    bool seatGroup(int groupSize, int &tableNumber); // false if no table fits
    bool placeOrder(int tableNumber, int position, int quantity); // false if not enough stock

    bool getSubtotal(int tableNumber, Money &subtotal) const;
    bool getTotal(int tableNumber, Money &total, int tipPercent = 0) const;
    bool printBill(int tableNumber, int tipPercent = 0) const; // Table stays busy
    bool payInFull(int tableNumber, int tipPercent = 0);
    bool paySplit(int tableNumber, int payers, Money shares[], int size, int tipPercent = 0);

    bool isOpen() const;
    bool hasHouseSpecial() const;
    MenuItem *getHouseSpecial() const;
    const Menu &getMenu() const;
    bool isTableOccupied(int tableNumber) const;

    static int getTableCount();

    ~Restaurant();
};

#endif
