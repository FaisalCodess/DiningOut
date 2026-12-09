// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef DRINK_H
#define DRINK_H

#include <string>
#include "Money.h"

using namespace std;

// Drink only keeps what is special for drinks.
// Name, code, price and stock are in MenuItem.
// In Phase 2 Drink will inherit from MenuItem.
class Drink {
private:
    string cupSize; // "small", "medium" or "large"
    bool isHot;     // true = hot, false = cold

    // Value is set in the .cpp file: LARGE_EXTRA_FILS = 500 (0.500 JD)
    static const int LARGE_EXTRA_FILS;

public:
    // If cupSize is not small, medium or large, we use "medium".
    Drink(string cupSize = "medium", bool isHot = false);

    // No dynamic memory, so the copy just copies the values.
    Drink(const Drink &d);

    // Returns false if s is not small, medium or large, and nothing changes.
    bool setCupSize(string s);
    void setIsHot(bool h);

    string getCupSize() const;
    bool getIsHot() const;

    // In Phase 2: price * quantity, plus 0.500 JD for each large drink.
    Money priceFor(int quantity) const;

    static int getLargeExtraFils();

    void print() const;

    // Nothing to delete here.
    ~Drink();
};

#endif
