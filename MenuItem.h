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
    string name;
    string *description;
    const int code;
    Money price;
    int stock;

    static int liveCount;
    static int nextCode;
    static const int MAX_NAME_LENGTH = 50;

public:
    MenuItem(string name = "NA", const Money &price = Money(), int stock = 0, string description = "NA");
    MenuItem(const MenuItem &m);

    MenuItem &setName(string n);
    MenuItem &setPrice(const Money &p);
    MenuItem &setPortions(int s);
    MenuItem &addPortions(int count = 1);
    void setDescription(string d);
    bool takePortions(int quantity);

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

    ~MenuItem();
};

#endif
