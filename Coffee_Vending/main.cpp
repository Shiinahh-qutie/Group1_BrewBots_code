#include <iostream> // for output and input
#include <iomanip>  // for Formatting
#include "Vendo.h"  // for run Function
#include "StartMenu.h" // for Interface
using namespace std;

int main() {
    // Set prices & numbers to only have 2 decimal places
    cout << fixed << setprecision(2); 
    // Hide the cursor on the terminal using ANSI
    cout << "\033[?25l" << flush; 

    Start start; // Creating an object for Start Menu 
    start.run(); // function run start menu

    Vendo vendoMachine; // Creating an object
    vendoMachine.run(); // running the code from the file Vendo.h

    return 0;
}