#pragma once        // for using it only once
#include <iostream> // input and output
#include <vector>   // for the dynamic array
#include "Console.h"// Custom Header file for Controlling inputs and outputs
#include "AddOn.h"  // Custom Header file for Getting Name & Prices of Add-Ons
using namespace std;

class AddOnMenu{
    // Encapsulation
    private:
        vector<AddOn> addOns;
    
    public:
        // Setter for Add-Ons Menu 
        AddOnMenu() {
            addOns = {
                // AddOn(name, smallprice, regprice, largeprice)
                AddOn("None"),
                AddOn("Extra Espresso Shot  ", 40, 50, 60),
                AddOn("Flavor Syrup         ", 25, 33, 40),
                AddOn("Oat / Almond Milk    ", 40, 50, 60),
                AddOn("Whipped Cream        ", 20, 30, 40),
                AddOn("Cold Foam            ", 40, 45, 50),
                AddOn("Caramel/Choco Drizzle", 15, 23, 30),
                AddOn("Chocolate Sauce      ", 20, 28, 35),
                AddOn("Honey                ", 15, 23, 30)
            };
        }

        // Getting User Selected Add-Ons
        AddOn select(Size size) const {
            int count = static_cast<int>(addOns.size());
            int choice = 0;

            do {
                // For the title
                Console::clear();
                Console::header("Pick Add-On");
                // Outputs Add-Ons on Screen
                for (int i = 0; i < count; i++) {
                    cout << Console::cyan("[" + to_string(i + 1) + "]") << addOns[i].getName();
                    if (!addOns[i].isNone()) {
                        cout << " (" << Console::rgb(80, 200, 120)
                             << "+P" << addOns[i].getPrice(size)
                             << Console::reset() << ")";
                    }
                    cout << endl;
                }

                // Getting User input
                Console::line();
                cout << "Enter yout choice: ";
                choice = Console::readInt();

                // if the choice is not in 1-4
                if (choice < 1 || choice > count) {
                    cout << Console::red("Invalid Add-On")
                         << Console::red("\nPlease pick the corresponding number for the order")
                         << flush;
                         Console::pause(2000);
                }
            } while (choice < 1 || choice > count);
            return addOns[choice -1]; // returns if they choose an option
        }
};