#include "reservation.h"

// Default constructor
reservation::reservation() {
    // Initialize with empty values
    partyPtr = nullptr;
    tablePtrVec.clear();
}

// Single table reservation constructor
reservation::reservation(shared_ptr<table> t, shared_ptr<party> p) {
    partyPtr = p;
    tablePtrVec.clear();
    tablePtrVec.push_back(t);

    // Set the reservation status
    if (t && p) {
        t->setReserved(true);
        p->setStatus(true);
    }
}

// Multiple table reservation constructor
reservation::reservation(vector<shared_ptr<table>> tables, shared_ptr<party> p) {
    partyPtr = p;
    tablePtrVec = tables;

    // Set the reservation status for all tables
    if (p) {
        p->setStatus(true);

        for (auto& table : tablePtrVec) {
            if (table) {
                table->setReserved(true);
            }
        }
    }
}

// Destructor - releases tables and party by setting their status to false
reservation::~reservation() {
    // Set party's seated status to false if it exists
    if (partyPtr) {
        partyPtr->setStatus(false);
    }

    // Set all tables' reserved status to false
    for (auto& table : tablePtrVec) {
        if (table) {
            table->setReserved(false);
        }
    }
    return;
}

// Getters
shared_ptr<party>& reservation::getParty() {
    return partyPtr;
}

vector<shared_ptr<table>>& reservation::getTables() {
    return tablePtrVec;
}

// Setters
void reservation::setParty(shared_ptr<party> p) {
    // If there was a previous party, set its seated status to false
    if (partyPtr) {
        partyPtr->setStatus(false);
    }

    partyPtr = p;

    // Set the new party's seated status to true if it exists and there are tables
    if (p && !tablePtrVec.empty()) {
        p->setStatus(true);
    }
}

void reservation::addTable(shared_ptr<table> t) {
    if (t) {
        tablePtrVec.push_back(t);
        t->setReserved(true);
    }
}

void reservation::setTables(const vector<shared_ptr<table>>& tables) {
    // Set all current tables' reserved status to false
    for (auto& table : tablePtrVec) {
        if (table) {
            table->setReserved(false);
        }
    }

    tablePtrVec = tables;

    // Set all new tables' reserved status to true
    for (auto& table : tablePtrVec) {
        if (table) {
            table->setReserved(true);
        }
    }
}

// Utility methods
bool reservation::isValid() const {
    return partyPtr && !tablePtrVec.empty();
}

void reservation::clear() {
    // Set party's seated status to false if it exists
    if (partyPtr) {
        partyPtr->setStatus(false);
    }

    // Set all tables' reserved status to false
    for (auto& table : tablePtrVec) {
        if (table) {
            table->setReserved(false);
        }
    }

    // Clear the pointers
    partyPtr = nullptr;
    tablePtrVec.clear();
}
