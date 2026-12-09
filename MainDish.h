// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MAINDISH_H
#define MAINDISH_H

#include <iostream>

using namespace std;

// MainDish only keeps what is special for main dishes.
// Name, code, price and stock are in MenuItem, ratings are in Rating.
// In Phase 2 MainDish will inherit from MenuItem and Rating.
class MainDish {
private:
    int spiceLevel; // 0 to 3
    int prepTime;   // In minutes, never negative

    // Value is set in the .cpp file: MAX_SPICE_LEVEL = 3
    static const int MAX_SPICE_LEVEL;

public:
    // If a value is wrong, we use 0 instead.
    MainDish(int spiceLevel = 0, int prepTime = 0);

    // No dynamic memory, so the copy just copies the values.
    MainDish(const MainDish &m);

    // Return false if the value is wrong, and nothing changes.
    bool setSpiceLevel(int s);
    bool setPrepTime(int t);

    int getSpiceLevel() const;
    int getPrepTime() const;

    static int getMaxSpiceLevel();

    void print() const;

    // Nothing to delete here.
    ~MainDish();
};

#endif
