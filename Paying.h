// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef PAYING_H
#define PAYING_H

#include "Money.h"
#include "MenuItem.h"

using namespace std;

// false if tipPercent is negative. Tip is rounded down to whole fils.
bool addTip(Money &bill, int tipPercent = 0);

// Shares add up to the bill and differ by 1 fils at most.
// false if payers < 1 or payers > size (not enough space in shares).
bool splitBill(const Money &bill, int payers, Money shares[], int size);

// Prints the item, quantity and line total. false if quantity < 1.
bool printReceipt(const MenuItem &item, int quantity);

#endif
