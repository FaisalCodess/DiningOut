// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef PAYING_H
#define PAYING_H

#include "Money.h"
#include "MenuItem.h"

using namespace std;

// Free functions (not inside any class).

// Adds the tip to the bill. The tip is rounded down to whole fils.
// Example: 10% of 1.255 JD is 125 fils (not 125.5).
// Returns false if tipPercent is negative, and the bill does not change.
bool addTip(Money &bill, int tipPercent = 0);

// Splits the bill into equal shares and writes them in shares[0] to shares[payers - 1].
// The shares add up to the bill exactly. The extra fils go 1 each to the first
// payers, so two shares are never more than 1 fils apart.
// Example: 10.000 JD for 3 payers gives 3.334, 3.333, 3.333.
// Returns false if payers is less than 1 or bigger than size
// (size = how many places the shares array has). Then shares does not change.
// Restaurant checks that payers is not more than the group size.
bool splitBill(const Money &bill, int payers, Money shares[], int size);

// Prints one line of the receipt: item name, quantity and line total.
// Returns false if quantity is less than 1, and nothing is printed.
bool printReceipt(const MenuItem &item, int quantity);

#endif
