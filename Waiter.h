// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef WAITER_H
#define WAITER_H

#include <iostream>
#include <string>
#include "Rating.h"

using namespace std;

// A waiter gets the rating members from Rating.
class Waiter : public Rating {
private:
    const int staffNumber; // Never changes
    string name;

public:
    Waiter(int number = 0, string waiterName = "NA");
    Waiter(const Waiter &w); // Same staff number, it is the same person

    void setName(string n);

    int getStaffNumber() const;
    string getName() const;

    void print() const; // Does not end the line

    ~Waiter();
};

Waiter::Waiter(int number, string waiterName)
    : Rating(), staffNumber(number), name(waiterName)
{
    cout << "[create] Waiter #" << staffNumber << endl;
}

Waiter::Waiter(const Waiter &w)
    : Rating(w), staffNumber(w.staffNumber), name(w.name)
{
    cout << "[create] Waiter #" << staffNumber << " (copy)" << endl;
}

void Waiter::setName(string n) {
    name = n;
}

int Waiter::getStaffNumber() const {
    return staffNumber;
}

string Waiter::getName() const {
    return name;
}

void Waiter::print() const {
    cout << "Waiter #" << staffNumber << " (" << name << ")";
}

Waiter::~Waiter() {
    cout << "[destroy] Waiter #" << staffNumber << endl;
}

#endif
