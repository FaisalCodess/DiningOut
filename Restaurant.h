// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#ifndef RESTAURANT_H
#define RESTAURANT_H

#include "Menu.h"
#include "Table.h"
#include "Money.h"

using namespace std;

class NightReport; // Forward declaration, we only need the name here

// Restaurant has one Menu and 20 Tables (composition).
// It controls seating, ordering, bills and payment.
// Table numbers are 1 to 20, and table number n is tables[n - 1].
class Restaurant {
private:
    Menu menu;
    Table tables[20];         // 20 is the same as TABLE_COUNT.
                              // Tables 1-12 have 4 seats, tables 13-20 have 6 seats.
    int houseSpecialPosition; // Menu position of the house special, -1 means not chosen yet
    bool open;                // false while we prepare the menu, true after openForService()

    // Value is set in the .cpp file: TABLE_COUNT = 20
    static const int TABLE_COUNT;

    // NightReport can read the private tables array.
    // We do this so we do not have to make the tables public.
    friend class NightReport;

public:
    // menuCapacity must be 1 to 50. If not, we use 50.
    // Sets the 20 tables, no house special, and not open yet.
    Restaurant(int menuCapacity = 50);

    // The copy has its own menu array (Menu copy constructor)
    // that points to the same items.
    Restaurant(const Restaurant &r);

    // Only before opening. Returns false if the restaurant is open
    // or the menu does not accept the item.
    bool addMenuItem(MenuItem &item);

    // Chooses the house special by code. It can be chosen only once.
    // Returns false if it is already chosen or the code is not in the menu.
    bool setHouseSpecial(int code);

    // Returns false if the menu is empty. After this we can seat guests.
    bool openForService();

    // Finds any free table with enough seats and puts its number in tableNumber.
    // Returns false if the restaurant is not open, groupSize is less than 1
    // or no table fits, and tableNumber does not change.
    bool seatGroup(int groupSize, int &tableNumber);

    // Returns false if the table is free, the position or quantity is wrong,
    // or there is not enough stock. Then nothing changes.
    // If it works, the quantity is added to the table and taken from the stock.
    bool placeOrder(int tableNumber, int position, int quantity);

    // Return false if the table number is wrong or the table is free.
    bool getSubtotal(int tableNumber, Money &subtotal) const;
    bool getTotal(int tableNumber, Money &total, int tipPercent = 0) const;

    // Prints the receipt. The table stays busy until payment is done.
    bool printBill(int tableNumber, int tipPercent = 0) const;

    // One person pays the whole total. Then the table is cleared and free.
    bool payInFull(int tableNumber, int tipPercent = 0);

    // The group splits the total into payers equal shares (written in shares).
    // payers must be 1 to the group size, and size is how many places
    // the shares array has. Returns false if something is wrong,
    // and then the table stays the same.
    bool paySplit(int tableNumber, int payers, Money shares[], int size, int tipPercent = 0);

    bool isOpen() const;
    bool hasHouseSpecial() const;
    MenuItem *getHouseSpecial() const; // Returns nullptr if not chosen yet
    const Menu &getMenu() const;
    bool isTableOccupied(int tableNumber) const;

    static int getTableCount();

    // Nothing to delete here. Menu and Table clean up after themselves.
    ~Restaurant();
};

#endif
