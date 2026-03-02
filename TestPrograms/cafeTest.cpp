#include <iostream>
#include "../cafe.h"

using namespace std;

int cafeTest() {
    // Create a cafe object
    cafe myCafe;
    
    // Test adding tables
    cout << "Testing table operations:" << endl;
    auto table1 = make_shared<table>(4);  // Table with 4 seats
    auto table2 = make_shared<table>(2);  // Table with 2 seats
    auto table3 = make_shared<table>(6);  // Table with 6 seats
    
    myCafe.push_back_table(table1);
    myCafe.push_back_table(table2);
    myCafe.push_back_table(table3);
    
    // Test sorting tables
    cout << "Tables before sorting:" << endl;
    for(const auto& table : myCafe.getTableVec()) {
        cout << "Table size: " << table->getSize() << endl;
    }
    
    myCafe.sortTable();
    
    cout << "\nTables after sorting:" << endl;
    for(const auto& table : myCafe.getTableVec()) {
        cout << "Table size: " << table->getSize() << endl;
    }
    
    // Test adding parties
    cout << "\nTesting party operations:" << endl;
    auto party1 = make_shared<party>("Smith", 4, 30, false);
    auto party2 = make_shared<party>("Jones", 2, 60, false);
    
    myCafe.push_back_party(party1);
    myCafe.push_back_party(party2);
    
    cout << "Parties in queue:" << endl;
    for(const auto& party : myCafe.getPartyVec()) {
        cout << "Party name: " << party->getName() 
             << ", Size: " << party->getSize() 
             << ", Time: " << party->getTime() << endl;
    }
    
    // Test reservations
    cout << "\nTesting reservation operations:" << endl;
    auto res1 = make_shared<reservation>(table1, party1);
    auto res2 = make_shared<reservation>(table2, party2);
    
    myCafe.push_back_reservation(res1);
    myCafe.push_back_reservation(res2);
    
    cout << "Current reservations:" << endl;
    for(size_t i = 0; i < myCafe.getReservationVec().size(); i++) {
        auto currentRes = myCafe.getReservationVec()[i];
        cout << "Reservation " << i + 1 << ": "
             << currentRes->getParty()->getName()
             << ", Size: " << currentRes->getParty()->getSize()
             << ", Time: " << currentRes->getParty()->getTime() << endl;
    }
    
    // Test erasing a reservation
    cout << "\nTesting reservation deletion:" << endl;
    myCafe.erase_reservation(0);  // Erase first reservation
    
    cout << "Reservations after deletion:" << endl;
    for(size_t i = 0; i < myCafe.getReservationVec().size(); i++) {
        auto currentRes = myCafe.getReservationVec()[i];
        cout << "Reservation " << i + 1 << ": "
             << currentRes->getParty()->getName()
             << ", Size: " << currentRes->getParty()->getSize()
             << ", Time: " << currentRes->getParty()->getTime() << endl;
    }
    
    return 0;
}