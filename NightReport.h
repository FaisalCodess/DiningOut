// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef NIGHTREPORT_H
#define NIGHTREPORT_H

#include <iostream>
#include "Restaurant.h"
#include "Table.h"
#include "Money.h"

using namespace std;

// Reads the tables as a friend of Restaurant, never changes them.
// Each table is read through Table's public const functions.
class NightReport {
private:
    const Restaurant *restaurant; // Not owned

public:
    NightReport(const Restaurant &r);
    NightReport(const NightReport &n); // Same restaurant pointer, nothing owned

    int countTablesUsed() const;   // Each table counted once
    int countGuestsServed() const; // Paid groups only
    Money totalRevenue() const;

    void print() const;

    ~NightReport();
};

NightReport::NightReport(const Restaurant &r) {
    restaurant = &r;
    cout << "[create] NightReport" << endl;
}

NightReport::NightReport(const NightReport &n) {
    restaurant = n.restaurant;
    cout << "[create] NightReport (copy)" << endl;
}

int NightReport::countTablesUsed() const {
    int used = 0;
    for (int i = 0; i < Restaurant::TABLE_COUNT; i++)
        if (restaurant->tables[i].wasUsed())
            used++;
    return used;
}

int NightReport::countGuestsServed() const {
    int guests = 0;
    for (int i = 0; i < Restaurant::TABLE_COUNT; i++)
        guests += restaurant->tables[i].getGuestsServed();
    return guests;
}

Money NightReport::totalRevenue() const {
    Money total;
    for (int i = 0; i < Restaurant::TABLE_COUNT; i++)
        total = total.add(restaurant->tables[i].getRevenue());
    return total;
}

void NightReport::print() const {
    for (int i = 0; i < Restaurant::TABLE_COUNT; i++) {
        const Table &table = restaurant->tables[i];
        if (table.wasUsed()) {
            cout << "  Table " << table.getNumber() << " used: "
                 << table.getGroupsSeated() << " group(s), "
                 << table.getGuestsServed() << " guest(s) in paid groups";
            if (!table.isAvailable())
                cout << " (current group not paid yet)";
            cout << endl;
        }
    }

    cout << "Distinct tables used: " << countTablesUsed()
         << " | Guests served (paid groups): " << countGuestsServed() << endl;
    cout << "Revenue tonight: ";
    totalRevenue().print();
    cout << endl;
}

NightReport::~NightReport() {
    cout << "[destroy] NightReport" << endl;
}

#endif
