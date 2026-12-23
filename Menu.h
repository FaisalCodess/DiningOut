// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENU_H
#define MENU_H

#include <iostream>
#include "MenuItem.h"
#include "Money.h"

using namespace std;

// Menu owns the pointer array only, not the items.
// Items are made outside Menu and must stay alive while Menu or a Table uses them.
// Whoever made the items deletes them, also when they were made with new.
// Every item is used through a MenuItem pointer, so the menu prints only the
// shared details and uses the normal price rule for all kinds of items.
// Do not assign one Menu to another, only copy construction is safe.
class Menu {
private:
    MenuItem **items; // Pointer to an array of pointers to MenuItem objects
    int capacity;     // 1 to 50
    int count;

    static const int MAX_CAPACITY; // 50

public:
    Menu(int menuCapacity = 50); // Uses 50 if menuCapacity is not 1 to 50
    Menu(const Menu &m);         // New array, same item pointers

    bool addItem(MenuItem &item); // false if full or code already exists

    MenuItem *getItem(int position) const; // nullptr if position is wrong
    int findPosition(int code) const;      // -1 if not found
    int getCapacity() const;
    int getCount() const;
    bool isFull() const;
    bool isValidPosition(int position) const;
    bool usesSameArray(const Menu &m) const; // Used to show the copy has its own array
    Money stockValue() const; // All portions at the normal price

    static int getMaxCapacity();

    void print() const;

    ~Menu(); // Deletes the array only, not the items
};

const int Menu::MAX_CAPACITY = 50;

Menu::Menu(int menuCapacity) {
    if (menuCapacity < 1 || menuCapacity > MAX_CAPACITY)
        menuCapacity = MAX_CAPACITY;

    capacity = menuCapacity;
    count = 0;
    items = new MenuItem *[capacity];
    for (int i = 0; i < capacity; i++)
        items[i] = nullptr;

    cout << "[create] Menu (capacity " << capacity << ")" << endl;
}

Menu::Menu(const Menu &m) {
    capacity = m.capacity;
    count = m.count;
    items = new MenuItem *[capacity]; // Its own array

    for (int i = 0; i < capacity; i++)
        items[i] = m.items[i]; // Same items, they are not copied

    cout << "[create] Menu (copy)" << endl;
}

bool Menu::addItem(MenuItem &item) {
    if (isFull())
        return false;
    if (findPosition(item.getCode()) != -1)
        return false;

    items[count] = &item;
    count++;
    return true;
}

MenuItem *Menu::getItem(int position) const {
    if (!isValidPosition(position))
        return nullptr;
    return items[position];
}

int Menu::findPosition(int code) const {
    for (int i = 0; i < count; i++)
        if (items[i]->getCode() == code)
            return i;
    return -1;
}

int Menu::getCapacity() const {
    return capacity;
}

int Menu::getCount() const {
    return count;
}

bool Menu::isFull() const {
    return count == capacity;
}

bool Menu::isValidPosition(int position) const {
    return position >= 0 && position < count;
}

bool Menu::usesSameArray(const Menu &m) const {
    return items == m.items;
}

Money Menu::stockValue() const {
    Money total;
    for (int i = 0; i < count; i++)
        total = total.add(items[i]->priceFor(items[i]->getStock()));
    return total;
}

int Menu::getMaxCapacity() {
    return MAX_CAPACITY;
}

void Menu::print() const {
    for (int i = 0; i < count; i++) {
        cout << "  " << i + 1 << ". ";
        items[i]->print(); // MenuItem::print, shared details only
        cout << endl;
    }
}

Menu::~Menu() {
    cout << "[destroy] Menu (pointer array only)" << endl;
    delete[] items;
}

#endif
