// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef RATING_H
#define RATING_H

#include <iostream>

using namespace std;

// Base class for MainDish, Dessert and Waiter. Each object has its own totals.
class Rating {
private:
    int sum;
    int count;

    static const int MIN_RATING; // 1
    static const int MAX_RATING; // 5

public:
    Rating(); // sum = 0, count = 0
    Rating(const Rating &r);

    bool addRating(int stars); // false if stars is not 1 to 5

    int getSum() const;
    int getCount() const;
    bool hasRatings() const;   // false means no ratings yet
    double getAverage() const; // 0 if no ratings, check hasRatings() first

    static int getMinRating();
    static int getMaxRating();

    // Not called print so it does not clash with MenuItem::print in MainDish and Dessert
    void printRating() const;

    ~Rating();
};

const int Rating::MIN_RATING = 1;
const int Rating::MAX_RATING = 5;

Rating::Rating() {
    sum = 0;
    count = 0;
    cout << "[create] Rating" << endl;
}

Rating::Rating(const Rating &r) {
    sum = r.sum;
    count = r.count;
    cout << "[create] Rating (copy)" << endl;
}

bool Rating::addRating(int stars) {
    if (stars < MIN_RATING || stars > MAX_RATING)
        return false;
    sum += stars;
    count++;
    return true;
}

int Rating::getSum() const {
    return sum;
}

int Rating::getCount() const {
    return count;
}

bool Rating::hasRatings() const {
    return count > 0;
}

double Rating::getAverage() const {
    if (count == 0)
        return 0;
    return static_cast<double>(sum) / count;
}

int Rating::getMinRating() {
    return MIN_RATING;
}

int Rating::getMaxRating() {
    return MAX_RATING;
}

void Rating::printRating() const {
    if (!hasRatings())
        cout << "no ratings";
    else
        cout << count << " rating(s), average " << getAverage();
}

Rating::~Rating() {
    cout << "[destroy] Rating" << endl;
}

#endif
