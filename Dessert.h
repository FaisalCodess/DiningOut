// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef DESSERT_H
#define DESSERT_H

#include <iostream>
#include "Money.h"

using namespace std;

// Dessert only keeps what is special for desserts.
// Name, code, price and stock are in MenuItem, ratings are in Rating.
// In Phase 2 Dessert will inherit from MenuItem and Rating.
class Dessert {
private:
    bool hasNuts; // true if the dessert has nuts

    // Value is set in the .cpp file: FREE_EVERY = 3 (every 3rd portion is free)
    static const int FREE_EVERY;

public:
    Dessert(bool hasNuts = false);

    // No dynamic memory, so the copy just copies the value.
    Dessert(const Dessert &d);

    void setHasNuts(bool n);

    bool getHasNuts() const;

    // In Phase 2: every 3rd portion is free.
    // Example: 7 portions, 2 are free, so we pay for 5.
    Money priceFor(int quantity) const;

    static int getFreeEvery();

    void print() const;

    // Nothing to delete here.
    ~Dessert();
};

#endif
