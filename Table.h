// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef TABLE_H
#define TABLE_H

#include "Menu.h"
#include "Money.h"

using namespace std;

// Table is one real table in the restaurant.
// Only one group can sit at a table at a time.
class Table {
private:
    int number;          // 1 to 20
    int seats;           // 4 or 6
    int groupSize;       // 0 means the table is free
    int quantities[50];  // quantities[i] = how many of menu item i this table ordered
                         // (50 is the same as MAX_ITEMS, the biggest menu)
    bool used;           // true if any group sat here tonight (for the night report)
    int guestsServed;    // Guests counted only after their group pays
    Money revenue;       // Composition: the money this table got tonight

    // Value is set in the .cpp file: MAX_ITEMS = 50
    static const int MAX_ITEMS;

public:
    // Needed because Restaurant has an array of 20 tables,
    // and an array of objects needs a constructor with no arguments.
    // Start state: free, no order, not used, nothing served.
    // Restaurant then calls setTable() to give each table its number and seats.
    Table(int number = 0, int seats = 4);

    // No dynamic memory, so the copy just copies everything.
    Table(const Table &t);

    // Returns false if n is not 1 to 20 or s is not 4 or 6.
    bool setTable(int n, int s);

    // Returns false if the table is not free or size is not 1 to seats.
    bool seatGroup(int size);

    // Adds quantity to the order. Returns false if the table is free,
    // position is wrong or quantity is less than 1.
    // It does NOT check the stock, Restaurant::placeOrder does that.
    bool addToOrder(int position, int quantity);

    // Called after the group pays. Adds paid to revenue, adds the group
    // to guestsServed, clears the order and frees the table.
    // Returns false if the table is free.
    bool completePayment(const Money &paid);

    int getNumber() const;
    int getSeats() const;
    int getGroupSize() const;
    int getQuantity(int position) const; // Returns 0 if position is wrong
    bool isAvailable() const;
    bool canSeat(int size) const;
    bool wasUsed() const;
    int getGuestsServed() const;
    Money getRevenue() const;

    // Adds price * quantity for every item ordered (without tip).
    Money calculateSubtotal(const Menu &menu) const;

    static int getMaxItems();

    void print() const;

    // Nothing to delete here.
    ~Table();
};

#endif
