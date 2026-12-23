// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MONEY_H
#define MONEY_H

#include <iostream>

using namespace std;

// No dynamic memory, so the compiler copy constructor and destructor are enough.
class Money {
private:
    int totalFils; // 1 JD = 1000 fils

public:
    Money(int dinars = 0, int fils = 0); // Money(2, 500) is 2.500 JD

    void setAmount(int dinars, int fils);

    int getTotalFils() const;
    int getDinars() const;
    int getFils() const;

    Money add(const Money &m) const;
    Money subtract(const Money &m) const;
    Money multiply(int quantity) const;
    Money divide(int parts) const;       // Rounded down, 0 JD if parts < 1
    Money percentage(int percent) const; // Rounded down, 0 JD if percent < 0

    bool isEqual(const Money &m) const;
    bool isLess(const Money &m) const;
    bool isGreater(const Money &m) const;
    bool isNegative() const;

    void print() const; // 333 fils prints as 0.333 JD
};

Money::Money(int dinars, int fils) {
    totalFils = dinars * 1000 + fils;
}

void Money::setAmount(int dinars, int fils) {
    totalFils = dinars * 1000 + fils;
}

int Money::getTotalFils() const {
    return totalFils;
}

int Money::getDinars() const {
    return totalFils / 1000;
}

int Money::getFils() const {
    return totalFils % 1000;
}

Money Money::add(const Money &m) const {
    return Money(0, totalFils + m.totalFils);
}

Money Money::subtract(const Money &m) const {
    return Money(0, totalFils - m.totalFils);
}

Money Money::multiply(int quantity) const {
    return Money(0, totalFils * quantity);
}

Money Money::divide(int parts) const {
    if (parts < 1)
        return Money();
    return Money(0, totalFils / parts);
}

Money Money::percentage(int percent) const {
    if (percent < 0)
        return Money();
    return Money(0, totalFils * percent / 100);
}

bool Money::isEqual(const Money &m) const {
    return totalFils == m.totalFils;
}

bool Money::isLess(const Money &m) const {
    return totalFils < m.totalFils;
}

bool Money::isGreater(const Money &m) const {
    return totalFils > m.totalFils;
}

bool Money::isNegative() const {
    return totalFils < 0;
}

void Money::print() const {
    int amount = totalFils;
    if (amount < 0) {
        cout << "-";
        amount = -amount;
    }

    int fils = amount % 1000;
    cout << amount / 1000 << ".";
    if (fils < 100)
        cout << "0";
    if (fils < 10)
        cout << "0";
    cout << fils << " JD";
}

#endif
