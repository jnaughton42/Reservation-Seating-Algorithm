// Testing Table Class.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "../table.h"
using namespace std; 

bool generateRandomBool() {
    srand(time(0));
    int a = rand() % 2;
    if (a) {
        return true; 
    }
    return false; 
}

int generateRandomSeat() {
    srand(time(0));
    int a = rand() % 10;
    return a; 
}

void boolToWord(bool a) {
    if (a) {
        cout << "Yes\n";
    }
    else {
        cout << "No\n"; 
    }
}

int tableTest()
{
    // check the constructor
    table t;
    cout << "Before initialization:\n"
        << "seating capacity: " << t.getSize() << endl;
    cout << "reserved: ";
    boolToWord(t.getReserved());

    cout << endl << endl; 
    // check the setters 
    bool status = generateRandomBool(); 
    t.setReserved(status);
    int seats = generateRandomSeat();
    try{ t.setSize(seats); }
    catch (const invalid_argument &i) { cout << i.what() << endl; }
    cout << "After setting reserve status to: ";
    boolToWord(status);
    cout << "and seating capacity to: " << seats << endl << endl; 
    cout << "seating capacity: " << t.getSize() << endl;
    cout << "reserved: ";
    boolToWord(t.getReserved());

    return 0; 
}
