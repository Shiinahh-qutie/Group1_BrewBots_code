#pragma once
#include <iostream>
#include "Console.h" 
#include "Size.h"
#include "Coffee.h"
#include "AddOn.h"
#include "Order.h"
#include "CoffeeMenu.h"
#include "AddOnMenu.h"
#include "Payment.h"
using namespace std;

class Vendo{
    private:
        CoffeeMenu coffeeMenu;
        AddOnMenu addOnMenu;
        Payment payment;

        void brew(const Coffee& coffee) const {
            cout << "Your " << coffee.getName() << " is being prepared..." << endl;
            Console::runProgress(50);
            cout << "Brewed Successfully!" << endl;
            Console::pause(2000);
        }

        bool chooseSize(const Coffee& coffee, Size& size) const {
            int choice = 0;

            do {
                Console::clear();
                Console::header("Pick Cup Size");
                cout << Console::cyan("[1]") << " Small  : "
                     << Console::rgb(80, 200, 120) << "P" << coffee.getPrice(Size::Small) 
                     << Console::reset() << endl;
                
                cout << Console::cyan("[2]") << " Regular: " 
                     << Console::rgb(80, 200, 120) << "P" << coffee.getPrice(Size::Regular) 
                     << Console::reset() << endl;
                     
                cout << Console::cyan("[3]") << " Large  : " 
                     << Console::rgb(80, 200, 120) << "P" << coffee.getPrice(Size::Large) 
                     << Console::reset() << endl;
                cout << Console::cyan("[4]") << " Change Flavor" << endl;
                Console::line();
                cout << "Enter your choice: ";
                choice = Console::readInt();

                if (choice < 1 || choice > 4) {
                    cout << Console::red("Invalid Size!") << flush;
                    Console::pause(2000);
                } 
            } while (choice < 1 || choice > 4);

                if (choice == 4) {
                    return false;
                }

                size = static_cast<Size>(choice);
                return true;
            } 
        
        void takeOrder() {
            bool orderDone = false;

            while (!orderDone) {
                Coffee coffee = coffeeMenu.select();

                Size size = Size::Small;
                if (!chooseSize(coffee, size)) {
                    cout << Console::gold("\nPlease wait...") << flush;
                    Console::pause(3000);
                    continue;
                }
                AddOn addOn = addOnMenu.select(size);
                Order order(coffee, size, addOn);
                
                brew(coffee);
                payment.process(order);
                Console::waitForEnter();
                orderDone = true;
            }
        }

        bool orderAgain() const {
            int choice = 0;

            do {
                Console::clear();
                Console::header("Thank you");
                cout << Console::cyan("[1]") << " Order Again\n";
                cout << Console::cyan("[2]") << " Exit\n";
                Console::line();
                cout << "Enter your choice: ";
                choice = Console::readInt();

                if (choice < 1 || choice > 2) {
                    cout << Console::red("Invalid choice!") << flush;
                    Console::pause(2000);
                } 
            } while (choice < 1 || choice > 2);
            return choice == 1;
        }
    public:
        void run() {
            bool again = true;

            while (again) {
                takeOrder();
                again = orderAgain();
            }

            Console::clear();
            Console::header("G1 - BrewBots");
            cout << Console::green("Thank you! Come again soon!\n");
        }    
};