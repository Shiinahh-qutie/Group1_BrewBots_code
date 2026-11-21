#pragma once
#include <iostream>
#include <string>
#include <thread>  //for sleep_for
#include <chrono>  //for time units
#include <limits>  //for clearing bad input
using namespace std;

// Console: screen, color and input helpers
class Console {
public:
    // ---------- Colors ----------     
    // Escape code that STARTS a color (\033[38;2;R;G;Bm)
    static string rgb(int r, int g, int b) {
        return "\033[38;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
    }

    // Escape code that STOPS the color
    static string reset() {
        return "\033[0m";
    }

    // Wraps text in a color and resets afterwards
    static string colored(const string& text, int r, int g, int b) {
        return rgb(r, g, b) + text + reset();
    }

    // Ready-made palette (change the numbers to restyle everything)
    static string gold(const string& text)  { return colored(text, 255, 200, 87); }
    static string green(const string& text) { return colored(text, 80, 200, 120); }
    static string red(const string& text)   { return colored(text, 235, 87, 87); }
    static string cyan(const string& text)  { return colored(text, 86, 204, 242); }
    static string brown(const string& text) { return colored(text, 160, 110, 70); }
    // ----------------------------

    static void clear() {
        // \x1B[2J clears the screen, \x1B[H moves the cursor to the top-left
        cout << "\033[2J\033[3J\033[H" << flush;
    }

    static void pause(int milliseconds) {
        this_thread::sleep_for(chrono::milliseconds(milliseconds));
    }

    static void line() {
        cout << brown(string(46, '=')) << endl;                           
    }

    static void printCentered(const string& text, int width = 46) {
        if (static_cast<int>(text.length()) >= width) {
            cout << gold(text) << endl;                                   
            return;
        }
        int padding = (width - static_cast<int>(text.length())) / 2;
        cout << string(padding, ' ') << gold(text) << endl;               
    }

    static void header(const string& title) {
        line();
        printCentered(title);
        line();
    }

    // Safely reads an integer. Returns -1 if the input is not a number.
    static int readInt() {
        int value;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return -1;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }

    // Waits until the user presses Enter
    static void waitForEnter() {
        cout << "\n" << cyan("Press Enter to continue...") << flush;      
        cin.get();
    }

    static void progressBar(int progress, int totalWidth) {
        int pos = (progress * totalWidth) / 100;

        cout << "[" << rgb(80, 200, 120);                                  
        for (int i = 0; i < pos; i++) {                                   
            cout << "■";
        }
        cout << reset();                                                   
        for (int i = pos; i < totalWidth; i++) {                          
            cout << "-";
        }
        cout << "] " << progress << "%" << "\r";
        cout.flush();
    }

    // Animates a bar from 0% to 100%, then wipes the line
    static void runProgress(int stepMilliseconds) {
        for (int progress = 0; progress <= 100; ++progress) {
            progressBar(progress, 20);
            pause(stepMilliseconds);
        }
        cout << "\r" << string(40, ' ') << "\r";
    }
};