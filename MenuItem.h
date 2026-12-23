// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef MENUITEM_H
#define MENUITEM_H

#include <iostream>
#include <string>
#include "Money.h"

using namespace std;

// Also used for plain items like bread. Base class of MainDish, Drink and Dessert.
// No assignment: the const code stops the compiler from making one.
class MenuItem {
private:
    string name;       // Up to 50 characters
    char *description; // Made with new, length + 1 chars, owned by the item
    const int code;    // Starts at 101, never reused or changed
    Money price;       // Never negative
    int stock;         // Never negative

    static int liveCount; // Goes up and down
    static int nextCode;  // Only goes up
    static const int MAX_NAME_LENGTH; // 50

public:
    MenuItem(string itemName = "Unnamed", const Money &itemPrice = Money(),
             int itemStock = 0, string itemDescription = "No description");
    MenuItem(const MenuItem &m); // New code and its own copy of the description

    // Return *this so we can chain them. Wrong values are ignored.
    MenuItem &setName(string n);      // Ignored if empty or over 50 chars
    MenuItem &setPrice(const Money &p); // Ignored if negative
    MenuItem &setPortions(int s);     // Ignored if negative
    MenuItem &addPortions(int count = 1); // Ignored if count < 1

    void setDescription(string d);   // Frees the old text, allocates the new one
    bool takePortions(int quantity); // false if not enough stock

    string getName() const;
    string getDescription() const;
    int getCode() const;
    Money getPrice() const;
    int getStock() const;
    bool hasStock(int quantity) const;
    Money priceFor(int quantity) const; // Normal rule: price x quantity

    static int getLiveCount();
    static int getNextCode();
    static int getMaxNameLength();

    void print() const; // Shared details only, does not end the line

    ~MenuItem(); // Deletes the description
};

int MenuItem::liveCount = 0;
int MenuItem::nextCode = 101;
const int MenuItem::MAX_NAME_LENGTH = 50;

MenuItem::MenuItem(string itemName, const Money &itemPrice, int itemStock, string itemDescription)
    : name("Unnamed"), description(nullptr), code(nextCode), price(), stock(0)
{
    nextCode++;
    liveCount++;

    // The setters check the values, wrong ones keep the defaults above
    setName(itemName);
    setPrice(itemPrice);
    setPortions(itemStock);
    setDescription(itemDescription);

    cout << "[create] MenuItem #" << code << " (" << name << ")" << endl;
}

MenuItem::MenuItem(const MenuItem &m)
    : name(m.name), description(nullptr), code(nextCode), price(m.price), stock(m.stock)
{
    nextCode++;
    liveCount++;
    setDescription(m.getDescription()); // Its own memory, not the same pointer

    cout << "[create] MenuItem #" << code << " (" << name << ")" << endl;
}

MenuItem &MenuItem::setName(string n) {
    int length = n.length();
    if (length >= 1 && length <= MAX_NAME_LENGTH)
        name = n;
    return *this;
}

MenuItem &MenuItem::setPrice(const Money &p) {
    if (!p.isNegative())
        price = p;
    return *this;
}

MenuItem &MenuItem::setPortions(int s) {
    if (s >= 0)
        stock = s;
    return *this;
}

MenuItem &MenuItem::addPortions(int count) {
    if (count >= 1)
        stock += count;
    return *this;
}

void MenuItem::setDescription(string d) {
    int length = d.length();
    char *newText = new char[length + 1]; // Exactly what the text needs

    for (int i = 0; i < length; i++)
        newText[i] = d[i];
    newText[length] = '\0';

    delete[] description;
    description = newText;
}

bool MenuItem::takePortions(int quantity) {
    if (!hasStock(quantity))
        return false;
    stock -= quantity;
    return true;
}

string MenuItem::getName() const {
    return name;
}

string MenuItem::getDescription() const {
    return string(description);
}

int MenuItem::getCode() const {
    return code;
}

Money MenuItem::getPrice() const {
    return price;
}

int MenuItem::getStock() const {
    return stock;
}

bool MenuItem::hasStock(int quantity) const {
    return quantity >= 1 && quantity <= stock;
}

Money MenuItem::priceFor(int quantity) const {
    if (quantity < 1)
        return Money();
    return price.multiply(quantity);
}

int MenuItem::getLiveCount() {
    return liveCount;
}

int MenuItem::getNextCode() {
    return nextCode;
}

int MenuItem::getMaxNameLength() {
    return MAX_NAME_LENGTH;
}

void MenuItem::print() const {
    cout << "#" << code << " " << name << " | ";
    price.print();
    cout << " base | stock " << stock << " | " << description;
}

MenuItem::~MenuItem() {
    cout << "[destroy] MenuItem #" << code << " (" << name << ")" << endl;
    delete[] description;
    liveCount--;
}

#endif
