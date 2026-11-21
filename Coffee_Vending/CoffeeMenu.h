#pragma once        // for using it only once
#include <iostream> // for output & input
#include <vector>   // for list/array
#include <algorithm>// function min() for minimum element in the range
#include "Console.h"// for using content of Console.h
#include "Coffee.h" // for Getters and Setters of Coffees
using namespace std;

class CoffeeMenu {
private:
    vector<Coffee> coffees; // for list of coffee <Coffee>
    int perPage;
    int page;

    int totalPages() const {
        int total = static_cast<int>(coffees.size());
        return (total + perPage - 1) / perPage; // (int(13 + 5 - 1)/5) = 3
    }

public:
    // Constructor for list of Coffe Flavor 
    CoffeeMenu(int itemsPerPage = 5) : perPage(itemsPerPage), page(0) {
        coffees = {
            Coffee("Americano",            110, 130, 150),
            Coffee("Espresso",              90, 105, 120),
            Coffee("Cappuccino",           130, 150, 170),
            Coffee("Café Latte",           140, 160, 180),
            Coffee("Café Mocha",           160, 180, 200),
            Coffee("Caramel Macchiato",    170, 190, 210),
            Coffee("Spanish Latte",        150, 170, 190),
            Coffee("Vanilla Latte",        160, 180, 200),
            Coffee("Hazelnut Latte",       160, 180, 200),
            Coffee("White Chocolate Mocha",180, 200, 220),
            Coffee("Flat White",           140, 160, 180),
            Coffee("Café Macchiato",       130, 145, 160),
            Coffee("Iced Coffee",          120, 135, 150)
        };
    }

    // Shows the menu until the user picks a valid coffee
    Coffee select() {
        while (true) { // infinitly loop here - (true)
            // for Title
            Console::clear();
            Console::header("BrewBots Vendo Machine");

            // initializing variables for Illiterating into Coffee Menu
            int start = page * perPage; // 0 * 5 = 0
            int end = min(start + perPage, static_cast<int>(coffees.size())); // 0 + 5 = 5, 13
            int count = end - start; // 13 - 0 = 13

            // Outputs All Flavors
            // 0 -> 0 < 13(true) -> 0+1 = 1 
            // loop for 13 times
            for (int i = start; i < end; i++) {
                // every iteration
                // 0 - 0 + 1 = 1, Coffe Name, \n
                cout << Console::cyan("[" + to_string(i - start + 1) + "] ")<< coffees[i].getName() << endl;
            }

            cout << Console::cyan("[" + to_string(perPage + 1) + "] ")
                 << (page < totalPages() - 1 ? "See more..." : "Back to first page...") // if else tertary
                 << endl;
                 
            cout << "\nPage " << page + 1 << " of " << totalPages() << endl;
            // getting users choice
            Console::line();
            cout << "Enter your Coffee: ";
            int choice = Console::readInt();
            Console::line();

            // The last number flips the page (wraps to page 1 after the last)
            if (choice == perPage + 1) {
                page = (page + 1) % totalPages();
                continue;
            }
            // if the choice is not Valid
            if (choice < 1 || choice > count) {
                cout << Console::red("Invalid Coffee.") << flush;
                Console::pause(2000);
                continue;
            }

            return coffees[start + choice - 1];
        }
    }
};