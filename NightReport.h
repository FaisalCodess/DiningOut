// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef NIGHTREPORT_H
#define NIGHTREPORT_H

#include "Restaurant.h"
#include "Money.h"

using namespace std;

// Reads the tables as a friend of Restaurant, never changes them.
class NightReport {
private:
    const Restaurant *restaurant; // Not owned

public:
    NightReport(const Restaurant &r);
    NightReport(const NightReport &n);

    int countTablesUsed() const;   // Each table counted once
    int countGuestsServed() const; // Paid groups only
    Money totalRevenue() const;

    void print() const;

    ~NightReport();
};

#endif
