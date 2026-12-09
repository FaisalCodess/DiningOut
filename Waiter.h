// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef WAITER_H
#define WAITER_H

#include <string>

using namespace std;

class Waiter {
private:
    const int staffNumber; // Never changes
    string name;

public:
    Waiter(int staffNumber = 0, string name = "NA");
    Waiter(const Waiter &w);

    void setName(string n);

    int getStaffNumber() const;
    string getName() const;

    void print() const;

    ~Waiter();
};

#endif
