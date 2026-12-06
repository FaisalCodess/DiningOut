// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef PAYING_H
#define PAYING_H

#include "Money.h"
#include "MenuItem.h"

using namespace std;

bool addTip(Money &bill, int tipPercent = 0);
bool splitBill(const Money &bill, int payers, Money shares[], int size);
bool printReceipt(const MenuItem &item, int quantity);

#endif
