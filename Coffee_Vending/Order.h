#pragma once        // for using it only once
#include <string>   // for variable string
#include "Size.h"   // Content of Size(small regular large)
#include "Coffee.h" // Content of Coffee(name price)
#include "AddOn.h"  // Content of Add-ons(addOnName price)
using namespace std;

class Order{
    // Encapsulation
    private:
        Coffee coffee;
        Size size;
        AddOn addOn;
    public:
        // Constructor
        Order(
            const Coffee& c, 
            Size s, 
            const AddOn& a
        ) : 
            coffee(c), 
            size(s), 
            addOn(a) {}

        // Gets the total of the product
        float getTotal() const {
            return coffee.getPrice(size) + addOn.getPrice(size);
        }

        // Getting Names of Coffee Ordered
        string getCoffeeName() const {
            return coffee.getName();
        }

        // Getting the description ordered
        string getDescription() const {
            string text = coffee.getName() + ", " + Coffee::sizeName(size);
            if (!addOn.isNone()) {
                text += ", " + addOn.getName();
            }
            return text;
        }
};
