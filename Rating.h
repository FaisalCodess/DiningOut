// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef RATING_H
#define RATING_H

#include <iostream>

using namespace std;

// Rating keeps the sum and the count of good ratings (1 to 5).
// Every rated object (dish, dessert, waiter) has its own totals.
// In Phase 2 MainDish, Dessert and Waiter will inherit from Rating.
class Rating {
private:
    int sum;   // Sum of all good ratings
    int count; // How many good ratings we got

    // Same for all objects. Values are set in the .cpp file
    // (like Box::count in the guide): MIN_RATING = 1, MAX_RATING = 5
    static const int MIN_RATING;
    static const int MAX_RATING;

public:
    // Starts with sum = 0 and count = 0 (no ratings yet)
    Rating();

    // No dynamic memory, so the copy just copies sum and count.
    Rating(const Rating &r);

    // Returns false if r is not 1 to 5, and nothing changes.
    bool addRating(int r);

    int getSum() const;
    int getCount() const;

    // false means no ratings yet. This is not the same as an average of 0.
    bool hasRatings() const;

    // Returns 0 if there are no ratings, so check hasRatings() first.
    double getAverage() const;

    static int getMinRating();
    static int getMaxRating();

    void print() const;

    // Nothing to delete here.
    ~Rating();
};

#endif
