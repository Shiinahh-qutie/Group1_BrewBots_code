#pragma once      // for using it only once
#include <string> // variable string
#include "Size.h" // uses the content of Size
using namespace std;

class Coffee {
    // Encapsulation
    private:
        string name;
        float smallPrice;
        float regularPrice;
        float largePrice;
    public:
        // Constructor - did this way for easier to read.
        // Ex. Coffee(string coffeName) : name(coffeName) {}
        // 50.00f - f means forces to display float value
        Coffee(
            string coffeeName, 
            float small = 50.00f,
            float regular = 65.00f,
            float large = 80.00f
        ) : 
            name(coffeeName), 
            smallPrice(small), 
            regularPrice(regular), 
            largePrice(large) 
        {}

        // Gets the Size Prices
        string getName() const {
            return name;
        }

        float getPrice(Size size) const {
            float price = largePrice;
            if (size == Size::Small) {
                price = smallPrice;
            }
            else if (size == Size::Regular) {
                price = regularPrice;
            }
            return price;
        }

        // Set Size Name
        static string sizeName(Size size) {
            string name = "Large";
            
            if (size == Size::Small) {
                name = "Small";
            }
            else if (size == Size::Regular) {
                name = "Regular";
            }
            return name;
        }    
};