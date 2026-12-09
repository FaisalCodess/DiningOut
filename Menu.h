// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENU_H
#define MENU_H

#include "MenuItem.h"

using namespace std;

// Menu owns the pointer array only, not the items.
// Items are made outside Menu and must stay alive while Menu or a Table uses them.
// Whoever made the items deletes them.
class Menu {
private:
    MenuItem **items; // Pointer to an array of pointers to MenuItem objects
    int capacity;     // 1 to 50
    int count;

    static const int MAX_CAPACITY; // 50, set in the .cpp

public:
    Menu(int capacity = 50); // Uses 50 if capacity is not 1 to 50
    Menu(const Menu &m);     // New array, same item pointers

    bool addItem(MenuItem &item); // false if full or code already exists

    MenuItem *getItem(int position) const; // nullptr if position is wrong
    int findPosition(int code) const;      // -1 if not found
    int getCapacity() const;
    int getCount() const;
    bool isFull() const;
    bool isValidPosition(int position) const;

    static int getMaxCapacity();

    void print() const;

    ~Menu(); // Deletes the array only, not the items
};

#endif
