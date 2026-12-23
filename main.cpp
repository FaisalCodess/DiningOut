// Mohammad Hamad 20250003
// Faisal Al Quishawi 20250112
// Lemar Al Salman 20250466
// Mohammad Abu Roumi 20250512

#include <iostream>
#include <string>
#include "Money.h"
#include "Rating.h"
#include "MenuItem.h"
#include "MainDish.h"
#include "Drink.h"
#include "Dessert.h"
#include "Waiter.h"
#include "Menu.h"
#include "Table.h"
#include "Restaurant.h"
#include "NightReport.h"
#include "Paying.h"

using namespace std;

void printHeading(string title) {
    cout << endl << title << endl;
}

int main() {
    printHeading("1. Inspect the static item counters");
    cout << "Live menu items: " << MenuItem::getLiveCount()
         << " | Next code: " << MenuItem::getNextCode() << endl;

    printHeading("2. Use Money");
    Money a(2, 500);
    Money b(1, 250);

    a.print(); cout << " + "; b.print(); cout << " = "; a.add(b).print(); cout << endl;
    a.print(); cout << " - "; b.print(); cout << " = "; a.subtract(b).print(); cout << endl;
    a.print(); cout << " x 3 = "; a.multiply(3).print(); cout << endl;
    a.print(); cout << " / 3 = "; a.divide(3).print(); cout << endl;

    b.print(); cout << " < "; a.print(); cout << ": ";
    if (b.isLess(a))
        cout << "yes" << endl;
    else
        cout << "no" << endl;

    Money oneDinar(1);
    Money parts[3];
    splitBill(oneDinar, 3, parts, 3);

    cout << "Split "; oneDinar.print(); cout << " among 3: ";
    int partsTotal = 0;
    for (int i = 0; i < 3; i++) {
        parts[i].print();
        if (i < 2)
            cout << ", ";
        partsTotal += parts[i].getTotalFils();
    }
    cout << endl << "Shares total exactly " << partsTotal << " fils." << endl;

    printHeading("3. Open the restaurant");
    int capacity = 0;
    cout << "Enter a menu capacity (1-50; try 4): ";
    cin >> capacity;
    while (capacity < 1 || capacity > Menu::getMaxCapacity()) {
        if (cin.eof()) {
            capacity = 4; // No more input, use the sample size
            break;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Capacity must be 1 to 50, try again: ";
        cin >> capacity;
    }
    cout << "Capacity selected: " << capacity << endl;

    // Extra items for big menus are made with new in step 9.
    // main owns them and deletes them after the restaurant is closed.
    MenuItem *extraItems[50] = {};
    int extraCount = 0;

    {
        // The items are made before the restaurant, so they are destroyed after it
        MainDish mansaf("Mansaf", Money(9, 500), 12, "Lamb, rice and jameed", 1, 25);
        Drink mintTea("Mint tea", Money(1, 500), 8, "Fresh mint", "large", true);
        Dessert baklava("Baklava", Money(2), 9, "Layered pastry", true);
        MenuItem bread; // Set up in step 4
        Restaurant restaurant(capacity, mansaf); // Mansaf is the house special

        printHeading("4. Set up a menu item");
        bread.setName("Taboon bread").setPrice(Money(0, 750)).setPortions(4);
        bread.setDescription("Warm flatbread");

        cout << "Bread stock: " << bread.getStock();
        bread.addPortions();
        cout << " -> " << bread.getStock();
        bread.addPortions(3);
        cout << " -> " << bread.getStock() << " (add 1, then add 3)" << endl;

        bread.setPrice(Money(0, -500));
        if (bread.getPrice().isEqual(Money(0, 750))) {
            cout << "Negative price refused; bread still costs ";
            bread.getPrice().print();
            cout << endl;
        }

        printHeading("5. Copy an item and change the original");
        {
            MenuItem breadCopy(bread);
            bread.setDescription("Warm flatbread served sliced");
            cout << "Original #" << bread.getCode() << ": " << bread.getDescription() << endl;
            cout << "Copy     #" << breadCopy.getCode() << ": " << breadCopy.getDescription() << endl;
        } // breadCopy is destroyed here
        cout << "Live items after destroying the copy: " << MenuItem::getLiveCount() << endl;
        cout << "The original survived: #" << bread.getCode() << " " << bread.getName() << endl;

        printHeading("6. Select the house special and read a const item");
        const MenuItem &special = restaurant.getHouseSpecial();
        cout << "House special: " << special.getName() << " | portions available: "
             << special.getStock() << " | selection stays fixed" << endl;
        cout << "Price for two plates: ";
        special.priceFor(2).print();
        cout << endl;
        {
            const MenuItem water("Water", Money(0, 500), 10, "Bottled still water");
            cout << "Read-only item: ";
            water.print(); // Only const functions can be called on water
            cout << endl;
            // water.setPrice(Money(1)); would not compile, water is const
        }

        printHeading("7. Display the three item types and their price rules");
        mansaf.print();
        cout << endl;
        mintTea.print();
        cout << endl;
        baklava.print();
        cout << endl;

        cout << "Direct call: 1 " << mintTea.getCupSize() << " " << mintTea.getName() << " (base ";
        mintTea.getPrice().print();
        cout << " + ";
        Money(0, Drink::getLargeExtraFils()).print();
        cout << ") = ";
        mintTea.priceFor(1).print();
        cout << endl;

        cout << "Direct call: 3 " << baklava.getName() << " (2 paid, 1 free) = ";
        baklava.priceFor(3).print();
        cout << endl;

        cout << "Normal rule on the same dessert: 3 " << baklava.getName() << " = ";
        baklava.MenuItem::priceFor(3).print();
        cout << endl;

        printHeading("8. Record ratings");
        Waiter waiter(17, "Sami");
        waiter.print();
        cout << " before ratings: ";
        waiter.printRating();
        cout << endl;

        mansaf.addRating(5);
        mansaf.addRating(4);
        cout << mansaf.getName() << ": ";
        if (!mansaf.addRating(6))
            cout << "six stars refused; ";
        mansaf.printRating();
        cout << endl;

        baklava.addRating(5);
        cout << baklava.getName() << ": ";
        baklava.printRating();
        cout << endl;

        waiter.addRating(4);
        cout << "Waiter #" << waiter.getStaffNumber() << ": ";
        waiter.printRating();
        cout << endl;

        printHeading("9. Fill and copy the menu");
        if (!restaurant.addMenuItem(mansaf))
            cout << "Duplicate item code refused." << endl;

        MenuItem *nextItems[3] = {&mintTea, &baklava, &bread};
        bool refused = false;
        for (int i = 0; i < 3 && !refused; i++) {
            if (!restaurant.addMenuItem(*nextItems[i])) {
                cout << "Menu full (" << restaurant.getMenu().getCount() << "/"
                     << restaurant.getMenu().getCapacity() << "): "
                     << nextItems[i]->getName() << " refused." << endl;
                refused = true;
            }
        }

        // Bigger menus keep getting extra items until one is refused
        while (!refused) {
            MenuItem *extra = new MenuItem("Extra item", Money(1), 5, "Added to fill the menu");
            if (restaurant.addMenuItem(*extra)) {
                extraItems[extraCount] = extra;
                extraCount++;
            }
            else {
                cout << "Menu full (" << restaurant.getMenu().getCount() << "/"
                     << restaurant.getMenu().getCapacity() << "): extra item refused." << endl;
                delete extra; // Never reached the menu, so it can go now
                refused = true;
            }
        }

        restaurant.getMenu().print();
        cout << "Stock value at base prices: ";
        restaurant.getMenu().stockValue().print();
        cout << endl;

        {
            Menu menuCopy(restaurant.getMenu());
            if (!menuCopy.usesSameArray(restaurant.getMenu())
                && menuCopy.getItem(0) == restaurant.getMenu().getItem(0))
                cout << "Menu copy: separate pointer array, same item objects." << endl;
            cout << "Copy capacity: " << menuCopy.getCapacity()
                 << " | Copy item count: " << menuCopy.getCount() << endl;
        } // Only the copy's array is deleted here
        cout << "After the copy is destroyed, the original still lists "
             << restaurant.getMenu().getItem(0)->getName() << "." << endl;

        restaurant.openForService();

        printHeading("10. Seat the first group and record an order");
        int tableNumber = 0;
        int otherTable = 0;
        int position = restaurant.getHouseSpecialPosition();

        if (restaurant.seatGroup(3, tableNumber))
            cout << "Table " << tableNumber << ": group of 3 seated (capacity "
                 << restaurant.getTableSeats(tableNumber) << ")." << endl;
        if (!restaurant.seatGroupAt(tableNumber, 1))
            cout << "Table " << tableNumber << ": second group refused while occupied." << endl;
        if (!restaurant.seatGroup(7, otherTable))
            cout << "Group of 7 refused: no table has enough seats." << endl;

        int stockBefore = special.getStock();
        if (restaurant.placeOrder(tableNumber, position, 2))
            cout << "Order recorded: 2 x " << special.getName() << "; stock "
                 << stockBefore << " -> " << special.getStock() << "." << endl;

        int tooMany = special.getStock() + 1;
        if (!restaurant.placeOrder(tableNumber, position, tooMany))
            cout << "Order for " << tooMany << " more refused; order remains "
                 << restaurant.getOrderQuantity(tableNumber, position)
                 << ", stock remains " << special.getStock() << "." << endl;

        printHeading("11. Print the bill, confirm payment, and reuse the table");
        restaurant.printBill(tableNumber, 10, 3);
        if (restaurant.isTableOccupied(tableNumber))
            cout << "After printing the bill, table " << tableNumber << " is still occupied." << endl;
        if (restaurant.paySplit(tableNumber, 3, 10))
            cout << "Payment completed; table " << tableNumber << " is available." << endl;

        if (restaurant.seatGroupAt(tableNumber, 2) && restaurant.placeOrder(tableNumber, position, 1))
            cout << "Table " << tableNumber << ": group of 2 seated and 1 x "
                 << special.getName() << " ordered." << endl;
        cout << "The second group chooses one payer; splitting is declined." << endl;
        restaurant.printBill(tableNumber);
        if (restaurant.payInFull(tableNumber))
            cout << "Second payment completed; table " << tableNumber << " is available again." << endl;

        printHeading("12. Print the night report");
        NightReport report(restaurant);
        report.print();

        printHeading("13. Close the restaurant");
        cout << "Closing: local objects are destroyed in the reverse order they were created." << endl;
    } // report, waiter, restaurant (then its menu), bread, baklava, mintTea, mansaf

    for (int i = 0; i < extraCount; i++)
        delete extraItems[i];

    cout << "Live menu items after closing: " << MenuItem::getLiveCount() << endl;
    return 0;
}
