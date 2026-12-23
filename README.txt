DiningOut - Phase 2 - Group 07

Members:
Mohammad Hamad        20250003
Faisal Al Quishawi    20250112
Lemar Al Salman       20250466
Mohammad Abu Roumi    20250512

How to run:
All classes are in the .h files, so only main.cpp needs to be compiled.

    g++ -std=c++17 main.cpp -o DiningOut
    DiningOut.exe

The program asks for the menu capacity at the start. Enter 4 to get
the same output as the sample.

What changed from Phase 1:
- Added inheritance: MainDish and Dessert inherit from MenuItem and
  Rating, Drink inherits from MenuItem, Waiter inherits from Rating.
- The description is now a char array made with new.
- Rating::print was renamed to printRating to avoid a name clash.
- Added divide and isNegative to Money.
- The house special is set in the Restaurant constructor and can't change.
- Added seatGroupAt, getTableSeats and getOrderQuantity to Restaurant.

ClassDiagram.pdf has the updated class diagram.
