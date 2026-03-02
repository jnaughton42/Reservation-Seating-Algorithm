#ifndef RESERVATION_H
#define RESERVATION_H

#include <vector>
#include <memory>
#include "party.h"
#include "table.h"
using namespace std;

class table;

class reservation {
private:
    shared_ptr<party> partyPtr;
    vector<shared_ptr<table>> tablePtrVec;
    
    // Utility methods
    bool isValid() const; // Check if reservation has valid party and at least one table
    void clear();

public:
    // Constructors
    reservation(); // Default constructor
    reservation(shared_ptr<table> t, shared_ptr<party> p); // Single table reservation
    reservation(vector<shared_ptr<table>> tables, shared_ptr<party> p); // Multiple table reservation

    // Destructor
    ~reservation();

    // Getters
    shared_ptr<party>& getParty();
    vector<shared_ptr<table>>& getTables();

    // Setters
    void setParty(shared_ptr<party> p);
    void addTable(shared_ptr<table> t);
    void setTables(const vector<shared_ptr<table>>& tables);
};

#endif // RESERVATION_H
