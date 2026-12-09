// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>
#include "Money.h"

using namespace std;

class MenuItem {
private:
    string name;         // Up to 50 characters
    string *description; // Made with new, owned by the item
    const int code;      // Starts at 101, never reused
    Money price;
    int stock;

    static int liveCount;
    static int nextCode;
    static const int MAX_NAME_LENGTH; // 50, set in the .cpp

public:
    MenuItem(); // "NA", 0 JD, stock 0
    MenuItem(string name, const Money &price, int stock, string description);
    MenuItem(const MenuItem &m); // New code and its own description

    // Return *this so we can chain them. Wrong values are ignored.
    MenuItem &setName(string n);
    MenuItem &setPrice(const Money &p);
    MenuItem &setPortions(int s);
    MenuItem &addPortions(int count = 1);

    void setDescription(string d);
    bool takePortions(int quantity); // false if not enough stock

    string getName() const;
    string getDescription() const;
    int getCode() const;
    Money getPrice() const;
    int getStock() const;
    bool hasStock(int quantity) const;
    Money priceFor(int quantity) const;

    static int getLiveCount();
    static int getNextCode();
    static int getMaxNameLength();

    void print() const;

    ~MenuItem(); // Deletes the description
};

#endif
