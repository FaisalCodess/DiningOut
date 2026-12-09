// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MONEY_H
#define MONEY_H

#include <iostream>

using namespace std;

// Money keeps the amount as fils only (1 JD = 1000 fils).
// Example: 2 JD and 350 fils is saved as 2350.
class Money {
private:
    int totalFils; // The whole amount in fils

public:
    // One constructor for everything. Money() gives 0.000 JD.
    // Example: Money(2, 350) is 2.350 JD.
    Money(int dinars = 0, int fils = 0);

    // Money has no dynamic memory, so the copy just copies totalFils.
    Money(const Money &m);

    void setAmount(int dinars, int fils);

    int getTotalFils() const;
    int getDinars() const; // Only the JD part, 2350 fils gives 2
    int getFils() const;   // Only the fils part, 2350 fils gives 350

    // These do not change this object, they return a new Money.
    Money add(const Money &m) const;
    Money subtract(const Money &m) const;
    Money multiply(int quantity) const;
    Money percentage(int percent) const; // Rounds down to whole fils

    bool isEqual(const Money &m) const;
    bool isLess(const Money &m) const;
    bool isGreater(const Money &m) const;

    // Prints in JD with 3 decimal places, 333 fils prints as 0.333 JD
    void print() const;

    // Nothing to delete here, Money has no dynamic memory.
    ~Money();
};

#endif
