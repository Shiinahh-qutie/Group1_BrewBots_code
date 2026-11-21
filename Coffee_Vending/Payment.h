#pragma once        // for using it only once
#include <iostream> // for output & input
#include <string>   // variable string
#include <vector>   // for dynamic Arrays
#include "Console.h"// Content of Console(display, user input)
#include "Order.h"  // Gets Content of Order(total price, description)
using namespace std;

class Payment {
    // Encapsulation
    private:
        vector<int> slots;
        // if inserted money is Valid
        bool isValid(int money) const {
            for (int slot : slots) {
                if (slot == money) {
                    return true;
                }
            }
            return false;
        }
        // Private Header to not change the content
        void showHeader(const Order& order) const {
            Console::clear();
            Console::header("Payment");
            cout << "Order: " << Console::cyan(order.getDescription()) << endl;
            Console::line();
        }
    public:
        // Constructor for Cash Slot 
        Payment() : slots{10, 20, 50, 100, 500} {}
        
        void process(const Order& order) const {
            float total = order.getTotal();
            float paid = 0;
            string message = "";

            while (paid < total) {
                showHeader(order);

                cout << "\nTotal    : P" << total << endl;
                cout << "Paid     : " << Console::rgb(80, 200, 120) 
                     << "P" << paid << Console::reset() << endl;
                cout << "Remaining: " << Console::rgb(80, 200, 120) 
                     << "P" << total - paid << Console::reset() << endl;

                cout << "\n" << Console::gold("=======Insert Money=======") << endl;
                for (int slot : slots) {
                    cout << Console::cyan("Slot: P" + to_string(slot))<< endl;
                }
                Console::line();

                if (!message.empty()) {
                    cout << message << endl;
                    message = "";
                }

                cout << "Insert: P";
                int money = Console::readInt();

                if (isValid(money)) {
                    paid += money;
                }
                else {
                    message = Console::red("Invalid Amount");
                }
            }

            float change = paid - total;

            showHeader(order);
            cout << "\nTotal : P" << total << endl;
            cout << "Paid  : " << Console::rgb(80, 200,120) 
                 << "P" << paid << Console::reset() << endl;

            cout << "\n" << Console::green("Payment Received") << endl;
            cout << "Change: " << Console::rgb(255, 200, 87) 
                 << "P"<< change << Console::reset() << endl;

            cout << "\nDispensing your " << order.getCoffeeName() << "..." << endl;
            Console::runProgress(10);
            cout << Console::green("Enjoy your coffee!") << endl;
        }
};
