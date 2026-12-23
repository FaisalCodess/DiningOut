// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef PAYING_H
#define PAYING_H

#include <iostream>
#include "Money.h"
#include "MenuItem.h"

using namespace std;

// false if tipPercent is negative. Tip is rounded down to whole fils.
// The bill is changed through the reference, keep a copy for the subtotal.
bool addTip(Money &bill, int tipPercent = 0);

// Shares add up to the bill and differ by 1 fils at most.
// false if payers < 1 or payers > size (not enough space in shares).
bool splitBill(const Money &bill, int payers, Money shares[], int size);

// Prints the item, quantity and line total. false if quantity < 1.
bool printReceipt(const MenuItem &item, int quantity);

bool addTip(Money &bill, int tipPercent) {
    if (tipPercent < 0)
        return false;
    bill = bill.add(bill.percentage(tipPercent));
    return true;
}

bool splitBill(const Money &bill, int payers, Money shares[], int size) {
    if (payers < 1 || payers > size || bill.isNegative())
        return false;

    Money share = bill.divide(payers); // Rounded down
    int leftover = bill.getTotalFils() - share.getTotalFils() * payers;

    // The first payers take one extra fils each until nothing is left
    for (int i = 0; i < payers; i++) {
        if (i < leftover)
            shares[i] = share.add(Money(0, 1));
        else
            shares[i] = share;
    }
    return true;
}

bool printReceipt(const MenuItem &item, int quantity) {
    if (quantity < 1)
        return false;
    cout << "  " << quantity << " x " << item.getName() << " = ";
    item.priceFor(quantity).print();
    cout << endl;
    return true;
}

#endif
