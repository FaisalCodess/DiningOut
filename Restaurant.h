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
    Table tables[20];
    int houseSpecialPosition;
    bool open;

    static const int TABLE_COUNT = 20;

    friend class NightReport;

public:
    Restaurant(int menuCapacity = 50);
    Restaurant(const Restaurant &r);

    bool addMenuItem(MenuItem &item);
    bool setHouseSpecial(int code);
    bool openForService();

    bool seatGroup(int groupSize, int &tableNumber);
    bool placeOrder(int tableNumber, int position, int quantity);

    bool getSubtotal(int tableNumber, Money &subtotal) const;
    bool getTotal(int tableNumber, Money &total, int tipPercent = 0) const;
    bool printBill(int tableNumber, int tipPercent = 0) const;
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
