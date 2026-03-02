#include <iostream>
#include <string>
#include "../reservation.h"
using namespace std;

void test (bool compare, string message){
    int spaces = 62 - message.length();
    if (compare){
        cout << message;
        for (int i = 0; i < spaces; i++){cout << " ";}
        cout << "- Success" << endl;
    }
    else {
        cout << message;
        for (int i = 0; i < spaces; i++){cout << " ";}
        cout << "- Fail" << endl;
    }
    return;
}

int reservationTest(){
    //Test constructors along with getters
    
    //Default constructor
    reservation res; //if construction fails, program will crash, so no test is needed
    test((res.getParty() == nullptr), "Default Constructor: partyPtr uninitiallized");
    test((res.getTables().empty()), "Default Constructor: tablePtrVec empty");
    cout << endl;
    
    //Single table constructor
    shared_ptr<table> tPtr = make_shared<table>();
    shared_ptr<party> pPtr = make_shared<party>(); 
    reservation res1(tPtr, pPtr);
    test((res1.getParty() != nullptr), "Single Table Constructor: partyPtr initiallized");
    test((res1.getParty().get() == pPtr.get()), "Single Table Constructor: partyPtr points to given party");
    test((res1.getTables().size() == 1), "Single Table Constructor: tablePtrVec holds one item");
    test((res1.getTables()[0].get() == tPtr.get()), "Single Table Constructor: tablePtrVec points to given table");
    test((res1.getParty()->getStatus() && res1.getTables()[0]->getReserved()), "Single Table Constructor: party and table booleans updated");
    cout << endl;
    
    //Table vector constructor
    shared_ptr<table> tPtr1 = make_shared<table>();
    vector<shared_ptr<table>> tables = {tPtr, tPtr1};
    reservation res2(tables, pPtr);
    test((res2.getParty() != nullptr), "Table Vector Constructor: partyPtr initiallized");
    test((res2.getParty().get() == pPtr.get()), "Table Vector Constructor: partyPtr points to given party");
    test((res2.getTables().size() == 2), "Table Vector Constructor: tablePtrVec holds two items");
    test(((res2.getTables()[0].get() == tPtr.get()) && (res2.getTables()[1].get() == tPtr1.get())), "Table Vector Constructor: tablePtrVec points to given tables");
    test((res2.getParty()->getStatus() && res2.getTables()[0]->getReserved() && res2.getTables()[1]->getReserved()), "Table Vector Constructor: party and table booleans updated");
    cout << endl;
    
    //Destructor
    {
        reservation res3(tables, pPtr);
    }
    test((!pPtr->getStatus()), "Destructor: party boolean updated");
    test((!tPtr->getReserved() && !tPtr1->getReserved()), "Destructor: tables booleans updated");
    pPtr->setStatus(true);
    tPtr->setReserved(true);
    cout << endl;
    
    //Setters
    
    //setParty
    shared_ptr<party> pPtr1 = make_shared<party>();
    res1.setParty(pPtr1);
    test(((res1.getParty().get() != pPtr.get()) && (res1.getParty().get() == pPtr1.get())), "setParty: party updated");
    test((!pPtr->getStatus() && pPtr1->getStatus()), "setParty: booleans updated");
    cout << endl;
    
    
    //addTable
    res1.addTable(tPtr1);
    test((res1.getTables()[1].get() == tPtr1.get()), "addTable: table added");
    test((tPtr1->getReserved()), "addTable: boolean updated");
    cout << endl;
    
    //setTables
    tables[0] = make_shared<table>();
    res1.setTables(tables);
    test(((res1.getTables()[0] == tables[0]) && (res1.getTables()[1] == tPtr1)), "setTable: tables updated");
    test((!tPtr->getReserved() && tPtr1->getReserved() && res1.getTables()[0]->getReserved()), "setTable: booleans updated");
    tPtr->setReserved(true);
    cout << endl;
    
    //Utility Methods
    /* Commented out because methods are private
    //clear
    res2.clear();
    test(((res2.getParty() == nullptr), (res2.getTables().empty())), "clear: removed party and table pointers");
    test((!tPtr->getReserved() && !tPtr1->getReserved() && !pPtr->getStatus()), "clear: booleans updated");
    cout << endl;
    
    //isValid
    test((!res2.isValid()), "isValid: false for cleared reservation");
    test((res1.isValid()), "isValid: true for populated reservation");
    */
    
    return 0;
}
