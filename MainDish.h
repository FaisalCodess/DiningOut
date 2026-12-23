// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MAINDISH_H
#define MAINDISH_H

#include <iostream>
#include <string>
#include "MenuItem.h"
#include "Rating.h"

using namespace std;

// A menu item that can be rated. Uses the normal MenuItem price rule.
class MainDish : public MenuItem, public Rating {
private:
    int spiceLevel; // 0 to 3
    int prepTime;   // Minutes

    static const int MAX_SPICE_LEVEL; // 3

public:
    MainDish(string itemName = "Unnamed", const Money &itemPrice = Money(),
             int itemStock = 0, string itemDescription = "No description",
             int spice = 0, int minutes = 0);
    MainDish(const MainDish &m);

    bool setSpiceLevel(int s); // false if not 0 to 3
    bool setPrepTime(int t);   // false if negative

    int getSpiceLevel() const;
    int getPrepTime() const;

    static int getMaxSpiceLevel();

    void print() const; // Shared details first, then its own

    ~MainDish();
};

const int MainDish::MAX_SPICE_LEVEL = 3;

MainDish::MainDish(string itemName, const Money &itemPrice, int itemStock,
                   string itemDescription, int spice, int minutes)
    : MenuItem(itemName, itemPrice, itemStock, itemDescription), Rating(),
      spiceLevel(0), prepTime(0)
{
    setSpiceLevel(spice);
    setPrepTime(minutes);
    cout << "[create] MainDish" << endl;
}

MainDish::MainDish(const MainDish &m)
    : MenuItem(m), Rating(m), spiceLevel(m.spiceLevel), prepTime(m.prepTime)
{
    cout << "[create] MainDish (copy)" << endl;
}

bool MainDish::setSpiceLevel(int s) {
    if (s < 0 || s > MAX_SPICE_LEVEL)
        return false;
    spiceLevel = s;
    return true;
}

bool MainDish::setPrepTime(int t) {
    if (t < 0)
        return false;
    prepTime = t;
    return true;
}

int MainDish::getSpiceLevel() const {
    return spiceLevel;
}

int MainDish::getPrepTime() const {
    return prepTime;
}

int MainDish::getMaxSpiceLevel() {
    return MAX_SPICE_LEVEL;
}

void MainDish::print() const {
    MenuItem::print();
    cout << " | spice " << spiceLevel << "/" << MAX_SPICE_LEVEL
         << " | prep " << prepTime << " min";
}

MainDish::~MainDish() {
    cout << "[destroy] MainDish" << endl;
}

#endif
