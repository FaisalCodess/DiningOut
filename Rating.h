// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef RATING_H
#define RATING_H

#include <iostream>

using namespace std;

class Rating {
private:
    int sum;
    int count;

    static const int MIN_RATING; // 1, set in the .cpp
    static const int MAX_RATING; // 5, set in the .cpp

public:
    Rating(); // sum = 0, count = 0
    Rating(const Rating &r);

    bool addRating(int r); // false if r is not 1 to 5

    int getSum() const;
    int getCount() const;
    bool hasRatings() const; // false means no ratings yet
    double getAverage() const;

    static int getMinRating();
    static int getMaxRating();

    void print() const;

    ~Rating();
};

#endif
