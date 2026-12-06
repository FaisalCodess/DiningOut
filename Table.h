// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef TABLE_H
#define TABLE_H

#include "Menu.h"
#include "Money.h"

using namespace std;

class Table {
private:
    int number;
    int seats;
    int groupSize;
    int quantities[50];
    bool used;
    int guestsServed;
    Money revenue;

    static const int MAX_ITEMS = 50;

public:
    Table(int number = 0, int seats = 4);
    Table(const Table &t);

    bool setTable(int n, int s);
    bool seatGroup(int size);
    bool addToOrder(int position, int quantity);
    bool completePayment(const Money &paid);

    int getNumber() const;
    int getSeats() const;
    int getGroupSize() const;
    int getQuantity(int position) const;
    bool isAvailable() const;
    bool canSeat(int size) const;
    bool wasUsed() const;
    int getGuestsServed() const;
    Money getRevenue() const;
    Money calculateSubtotal(const Menu &menu) const;

    static int getMaxItems();

    void print() const;

    ~Table();
};

#endif
