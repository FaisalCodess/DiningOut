// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MONEY_H
#define MONEY_H

#include <iostream>

using namespace std;

class Money {
private:
    int totalFils; // 1 JD = 1000 fils

public:
    Money(int dinars = 0, int fils = 0);
    Money(const Money &m); // No dynamic memory, normal copy is enough

    void setAmount(int dinars, int fils);

    int getTotalFils() const;
    int getDinars() const;
    int getFils() const;

    Money add(const Money &m) const;
    Money subtract(const Money &m) const;
    Money multiply(int quantity) const;
    Money percentage(int percent) const; // Rounded down to whole fils

    bool isEqual(const Money &m) const;
    bool isLess(const Money &m) const;
    bool isGreater(const Money &m) const;

    void print() const; // 333 fils prints as 0.333 JD

    ~Money();
};

#endif
