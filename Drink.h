// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef DRINK_H
#define DRINK_H

#include <string>
#include "Money.h"

using namespace std;

class Drink {
private:
    string cupSize; // small, medium or large
    bool isHot;

    static const int LARGE_EXTRA_FILS; // 500, set in the .cpp

public:
    Drink(string cupSize = "medium", bool isHot = false);
    Drink(const Drink &d);

    bool setCupSize(string s); // false if not small, medium or large
    void setIsHot(bool h);

    string getCupSize() const;
    bool getIsHot() const;

    Money priceFor(int quantity) const; // +0.500 JD per large drink

    static int getLargeExtraFils();

    void print() const;

    ~Drink();
};

#endif
