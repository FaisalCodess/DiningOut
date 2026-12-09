// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>
#include "Money.h"

using namespace std;

// MenuItem keeps the data that every item has.
// It is also used as a plain item.
// In Phase 2 MainDish, Drink and Dessert will inherit from MenuItem.
class MenuItem {
private:
    string name;         // Up to 50 characters
    string *description; // We make it with new, so this item owns it
    const int code;      // Starts at 101, it never changes and is never reused
    Money price;         // Composition: every item has one Money price
    int stock;           // How many portions are left, never negative

    static int liveCount; // How many items are alive right now
    static int nextCode;  // The code the next new item will get (starts at 101)

    // Value is set in the .cpp file: MAX_NAME_LENGTH = 50
    static const int MAX_NAME_LENGTH;

public:
    // Default item: name "NA", price 0.000 JD, stock 0, description "NA".
    // It gets a new code like any other item.
    MenuItem();

    // If name is longer than 50 characters or stock is negative,
    // we use the default values instead.
    MenuItem(string name, const Money &price, int stock, string description);

    // The copy is a new item: it gets a NEW code and its own description
    // (we use new to make another string, so they do not share it).
    MenuItem(const MenuItem &m);

    // These setters return the item itself (*this), so we can chain them:
    // item.setName("Tea").setPrice(Money(1, 0)).setPortions(10);
    // If the value is wrong (name too long, negative price or stock,
    // count less than 1), nothing changes and the item is still returned.
    MenuItem &setName(string n);
    MenuItem &setPrice(const Money &p);
    MenuItem &setPortions(int s);
    MenuItem &addPortions(int count = 1);

    void setDescription(string d);

    // Removes quantity from stock. Returns false if quantity is less than 1
    // or more than the stock, and the stock does not change.
    bool takePortions(int quantity);

    string getName() const;
    string getDescription() const;
    int getCode() const;
    Money getPrice() const;
    int getStock() const;
    bool hasStock(int quantity) const;

    // Normal price: price * quantity
    Money priceFor(int quantity) const;

    // We can call these before any item exists, e.g. MenuItem::getNextCode()
    static int getLiveCount();
    static int getNextCode();
    static int getMaxNameLength();

    void print() const;

    // Deletes the description and makes liveCount smaller by 1.
    ~MenuItem();
};

#endif
