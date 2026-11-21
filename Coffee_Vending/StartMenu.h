#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Console.h"
using namespace std;

class Start {
    private:
        string teamName;
        vector<string> members;

        void showMembers() const {
            Console::clear();
            Console::header("Members");

            for (const string& member : members) {
                cout << Console::cyan("- ") << member << endl;
            }
            
            Console::line();
            Console::waitForEnter();
        }

        void showChangelogs() const {
            Console::clear();
            Console::header("Changelogs");

            ifstream file("Changelog.txt");

            if (!file.is_open()) {
                cout << Console::red("Could not open Changelog.txt") << endl;
            }
            else {
                string text;
                while(getline(file, text)) {
                    cout << text << endl;
                }
            }
            file.close();
            Console::line();
            Console::waitForEnter();
        }
    public:
        Start() : teamName("G1 - BrewBots") {
            members = {
                "Alvarez, Bianca Nicole",
                "Ballesca, Ashley",
                "Barrot, Nash Dion",
                "Bascon, John Ritz",
                "Fernandez, Franck",
                "Rodrigueza, Aaron",
            };
        }

        void run() const {
            int choice = 0;

            do {
                Console::clear();
                Console::header(teamName);
                cout << Console::cyan("[1] Members\n");
                cout << Console::cyan("[2] Changelogs\n");
                cout << Console::cyan("[3] Proceed to Machine\n");
                Console::line();
                cout << "Enter your Choice: ";
                choice = Console::readInt();

                switch(choice) {
                    case 1:
                      showMembers();
                      break;

                    case 2:
                      showChangelogs();
                      break;

                    case 3:  
                      break;

                    default:
                      cout << Console::red("Invalid choice!");
                      Console::pause(2000);
                      break; 
                }
            } while(choice != 3);
        }
};
