// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef DESSERT_H
#define DESSERT_H

#include <iostream>
#include "Money.h"

using namespace std;

class Dessert {
private:
    bool hasNuts;

    static const int FREE_EVERY; // 3, set in the .cpp

public:
    Dessert(bool hasNuts = false);
    Dessert(const Dessert &d);

    void setHasNuts(bool n);

    bool getHasNuts() const;

    Money priceFor(int quantity) const; // Every 3rd one is free

    static int getFreeEvery();

    void print() const;

    ~Dessert();
};

#endif
