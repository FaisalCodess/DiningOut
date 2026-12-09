// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENU_H
#define MENU_H

#include "MenuItem.h"

using namespace std;

// OWNERSHIP RULE:
// Menu owns the array of pointers only, NOT the items.
// The items are made outside Menu (in main or with new).
// They must stay alive while Menu or any Table is using them.
// Whoever made the items must delete them after we finish using them.
// The destructor of Menu deletes the array only, never the items.
class Menu {
private:
    // Pointer to an array of pointers to MenuItem objects.
    // Think of it like this:
    //   items[0] -> points to an item (for example Tea)
    //   items[1] -> points to another item (for example Burger)
    // items[i] is a MenuItem* (the address of an item that lives outside).
    // In the .cpp file we make the array with: items = new MenuItem*[capacity];
    // and delete it with: delete[] items;
    // The position i never changes, so Table can use it as an index.
    MenuItem **items;
    int capacity; // The size of the array, from 1 to 50
    int count;    // How many items we added so far (count <= capacity)

    // Value is set in the .cpp file: MAX_CAPACITY = 50
    static const int MAX_CAPACITY;

public:
    // capacity must be 1 to 50. If not, we use 50.
    Menu(int capacity = 50);

    // Makes a NEW array with the same capacity and copies the pointers into it.
    // The two menus point to the same items, but each has its own array.
    Menu(const Menu &m);

    // Saves the address of item in the next free place.
    // Returns false if the menu is full or an item with the same code
    // is already in the menu, and nothing changes.
    bool addItem(MenuItem &item);

    // Returns nullptr (no item) if position is wrong.
    MenuItem *getItem(int position) const;

    // Returns -1 if no item has this code.
    int findPosition(int code) const;

    int getCapacity() const;
    int getCount() const;
    bool isFull() const;
    bool isValidPosition(int position) const; // 0 to count - 1

    static int getMaxCapacity();

    void print() const;

    // Deletes the array only (delete[] items), not the items.
    ~Menu();
};

#endif
