// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MAINDISH_H
#define MAINDISH_H

#include <iostream>

using namespace std;

class MainDish {
private:
    int spiceLevel; // 0 to 3
    int prepTime;   // Minutes

    static const int MAX_SPICE_LEVEL; // 3, set in the .cpp

public:
    MainDish(int spiceLevel = 0, int prepTime = 0);
    MainDish(const MainDish &m);

    bool setSpiceLevel(int s); // false if not 0 to 3
    bool setPrepTime(int t);   // false if negative

    int getSpiceLevel() const;
    int getPrepTime() const;

    static int getMaxSpiceLevel();

    void print() const;

    ~MainDish();
};

#endif
