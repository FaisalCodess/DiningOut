// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENU_H
#define MENU_H

#include "MenuItem.h"

using namespace std;

class Menu {
private:
    MenuItem **items;
    int capacity;
    int count;

    static const int MAX_CAPACITY = 50;

public:
    Menu(int capacity = 50);
    Menu(const Menu &m);

    bool addItem(MenuItem &item);

    MenuItem *getItem(int position) const;
    int findPosition(int code) const;
    int getCapacity() const;
    int getCount() const;
    bool isFull() const;
    bool isValidPosition(int position) const;

    static int getMaxCapacity();

    void print() const;

    ~Menu();
};

#endif
