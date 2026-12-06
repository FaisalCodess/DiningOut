// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef NIGHTREPORT_H
#define NIGHTREPORT_H

#include "Restaurant.h"
#include "Money.h"

using namespace std;

class NightReport {
private:
    const Restaurant *restaurant;

public:
    NightReport(const Restaurant &r);
    NightReport(const NightReport &n);

    int countTablesUsed() const;
    int countGuestsServed() const;
    Money totalRevenue() const;

    void print() const;

    ~NightReport();
};

#endif
