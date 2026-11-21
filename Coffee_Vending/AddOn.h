#pragma once      // for using it only once
#include <string> // varaible for string
#include "Size.h" // for Size of Cup
using namespace std;

class AddOn {
    private:
        string name;
        float smallPrice;
        float regularPrice;
        float largePrice;

    public:
        // Constructor - did this way for easier to read.
        AddOn(
            string addOnName, 
            float smallPrice = 0,
            float regularPrice = 0,
            float largePrice = 0
        ) : 
            name(addOnName), 
            smallPrice(smallPrice),
            regularPrice(regularPrice),
            largePrice(largePrice)
        {}
        // Get name & price
        string getName() const {
            return name;
        }

        float getPrice(Size size) const {
            switch(size) {
              case Size::Small: return smallPrice;
              case Size::Regular: return regularPrice;
              default: return largePrice;
            }  
        }

        // if picked no AddOn
        bool isNone() const {
            return smallPrice == 0 && regularPrice == 0 && largePrice == 0;
    }
};