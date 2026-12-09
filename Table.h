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
    int seats;          // 4 or 6
    int groupSize;      // 0 means free
    int quantities[50]; // Indexed by menu position, 50 = MAX_ITEMS
    bool used;          // true if any group sat here tonight
    int guestsServed;   // Counted after payment only
    Money revenue;

    static const int MAX_ITEMS; // 50, set in the .cpp

public:
    Table(int number = 0, int seats = 4); // Needed for the array in Restaurant
    Table(const Table &t);

    bool setTable(int n, int s);
    bool seatGroup(int size);                       // false if busy or too big
    bool addToOrder(int position, int quantity);    // Stock is checked in Restaurant
    bool completePayment(const Money &paid);        // Clears the order and frees the table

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
