// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef NIGHTREPORT_H
#define NIGHTREPORT_H

#include "Restaurant.h"
#include "Money.h"

using namespace std;

// NightReport is a friend of Restaurant, so it can read the private tables.
// Then it uses only the public const functions of Table.
// It never changes the restaurant or the tables.
class NightReport {
private:
    // Points to the restaurant we report on. We do not own it,
    // so the restaurant must stay alive while we use the report.
    const Restaurant *restaurant;

public:
    NightReport(const Restaurant &r);

    // The copy points to the same restaurant, this is fine
    // because we do not own it.
    NightReport(const NightReport &n);

    // Each table is counted once, even if many groups sat there.
    int countTablesUsed() const;

    // Only guests whose group already paid.
    int countGuestsServed() const;

    Money totalRevenue() const;

    // Prints each used table and the totals.
    void print() const;

    // Nothing to delete here, we do not own the restaurant.
    ~NightReport();
};

#endif
