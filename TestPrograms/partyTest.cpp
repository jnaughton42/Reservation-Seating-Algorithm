#include <iostream>
#include <fstream>
#include <string>
#include "../party.h"

using namespace std;

void displayParty(const party& p, const string& label) {
    cout << "--- " << label << " ---" << endl;
    cout << "Name: " << p.getName() << endl;
    cout << "Size: " << p.getSize() << endl;
    cout << "Time: " << p.getTime() << endl;
    cout << "Seated: " << (p.getStatus() ? "Yes" : "No") << endl;
    cout << endl;
}

int partyTest() {
    // Test default constructor
    party defaultParty;
    displayParty(defaultParty, "Default Constructor");
    
    // Test parameterized constructor
    party customParty("Smith", 4, 1830, false);
    displayParty(customParty, "Custom Constructor");
    
    // Test setters
    defaultParty.setName("Johnson");
    defaultParty.setSize(2);
    defaultParty.setTime(1900);
    defaultParty.setStatus(true);
    displayParty(defaultParty, "After Using Setters");
    
    // Test assignment operator overload
    party assignedParty;
    assignedParty = "Brown,6,2000";
    displayParty(assignedParty, "After Assignment Operator");
    
    // Test file input with operator overload
    // First create a test file
    ofstream testFile("parties.txt");
    testFile << "Garcia,3,1730" << endl;
    testFile << "Wilson,8,1845" << endl;
    testFile.close();
    
    // Now read from the file
    fstream inFile("parties.txt");
    if (inFile.is_open()) {
        party fileParty1, fileParty2;
        
        inFile >> fileParty1;
        displayParty(fileParty1, "First Party from File");
        
        inFile >> fileParty2;
        displayParty(fileParty2, "Second Party from File");
        
        inFile.close();
    } else {
        cout << "Failed to open file for reading." << endl;
    }
    
    // Test error handling
    try {
        party badParty;
        badParty = "InvalidFormat"; // This should cause an error in real-world code
        cout << "Warning: Error handling not implemented for invalid string format" << endl;
    } catch (const exception& e) {
        cout << "Exception caught: " << e.what() << endl;
    }
    
    cout << "Party class test completed." << endl;
    
    return 0;
}
