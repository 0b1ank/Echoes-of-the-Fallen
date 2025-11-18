#include "Element.h"
#include <iostream>

using std::cout;
using std::endl;
using std::cin;

int displayElementMenu() {
    cout << endl;
    cout << "SELECT YOUR ELEMENT" << endl;
    cout << "1. Fire" << endl;
    cout << "2. Water" << endl;
    cout << "3. Earth" << endl;
    cout << "4. Air" << endl;
    cout << "5. Light" << endl;
    cout << "6. Dark" << endl;
    cout << "Enter a choice (1-6): ";

    int choice;
    cin >> choice;
    return choice;
}