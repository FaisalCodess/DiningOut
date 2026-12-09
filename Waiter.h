// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef WAITER_H
#define WAITER_H

#include <string>

using namespace std;

// A waiter has a staff number that never changes and a name.
// Ratings will come from Rating in Phase 2 (Waiter will inherit from Rating).
class Waiter {
private:
    const int staffNumber; // const: set once in the constructor, never changes
    string name;

public:
    // Default waiter: staff number 0 and name "NA".
    Waiter(int staffNumber = 0, string name = "NA");

    // No dynamic memory, so the copy just copies the values.
    Waiter(const Waiter &w);

    void setName(string n);

    int getStaffNumber() const;
    string getName() const;

    void print() const;

    // Nothing to delete here.
    ~Waiter();
};

#endif
