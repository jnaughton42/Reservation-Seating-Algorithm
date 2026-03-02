#include "party.h"
#include <string>
#include <fstream>

using namespace std;

// Validation functions
void validateName(const string& nm) {
    if (nm.empty()) {
        throw PartyException("Party name cannot be empty");
    }
    if (nm.length() > 50) {
        throw PartyException("Party name is too long (max 50 characters)");
    }
}

void validateSize(int sz) {
    if (sz <= 0) {
        throw PartyException("Party size must be greater than 0");
    }
}

void validateTime(int tm) {
    if (tm <= 0) {
        throw PartyException("Invalid time format (must be above 0)");
    }
}

void validateTimeFormat(const string& timeStr) {
    for (char c : timeStr) {
        if (!isdigit(c)) { //Doesn't allow for spaces
            throw PartyException("Time must contain only digits");
        }
    }
}

//Insertion Operator Overload
fstream& operator>> (fstream& fin, party& obj) {
    string input;
    char com = ',';
    if (!getline(fin, input)) {
        throw PartyException("Error reading from file");
    }

    try {
        size_t firstComma = input.find(com);
        size_t secondComma = input.find(com, firstComma + 1);
        
        if (firstComma == string::npos || secondComma == string::npos) {
            throw PartyException("Invalid file format: missing commas");
        }

        string name = input.substr(0, firstComma);
        string sizeStr = input.substr(firstComma + 1, secondComma - firstComma - 1);
        string timeStr = input.substr(secondComma + 1);

        validateName(name);
        int size = stoi(sizeStr);
        validateSize(size);
        int time = stoi(timeStr);
        validateTime(time);

        obj.name = name;
        obj.size = size;
        obj.time = time;
        obj.seated = false;

    } catch (const std::invalid_argument&) {
        throw PartyException("Invalid number format in input");
    } catch (const std::out_of_range&) {
        throw PartyException("Number out of range in input");
    }

    return fin;
}

//Constructor
party::party(const std::string nm, const int sz, const int tm, const bool stat) {
    validateName(nm);
    validateSize(sz);
    validateTime(tm);
    
    name = nm;
    size = sz;
    time = tm;
    seated = stat;
}

party::party(const std::string nm, const int sz, const int tm) {
    validateName(nm);
    validateSize(sz);
    validateTime(tm);
    
    name = nm;
    size = sz;
    time = tm;
    seated = false;
}

party::party() {
    name = "noName";
    size = 0;
    time = 0;
    seated = false;
}

//Setters
void party::setName(const string nm) {
    validateName(nm);
    name = nm;
}

void party::setSize(const int sz) {
    validateSize(sz);
    size = sz;
}

void party::setTime(const int tm) {
    validateTime(tm);
    time = tm;
}

void party::setStatus(const bool stat) {
    seated = stat;
}

//Getters

string party::getName() const {
    return name;
}

int party::getSize() const {
    return size;
}

int party::getTime() const {
    return time;
}

bool party::getStatus() const {
    return seated;
}

//Assignment Operator Overload
const party& party::operator=(const string& input) {
    char com = ',';

    try {
        size_t firstComma = input.find(com);
        size_t secondComma = input.find(com, firstComma + 1);
        
        if (firstComma == string::npos || secondComma == string::npos) {
            throw PartyException("Invalid input format: missing commas");
        }

        string name = input.substr(0, firstComma);
        string sizeStr = input.substr(firstComma + 1, secondComma - firstComma - 1);
        string timeStr = input.substr(secondComma + 1);

        validateName(name);
        int size = stoi(sizeStr);
        validateSize(size);
        validateTimeFormat(timeStr);  // Add format check
        int time = stoi(timeStr);
        validateTime(time);

        this->name = name;
        this->size = size;
        this->time = time;

    } catch (const PartyException& e) {
        throw PartyException("Assignment failed: " + string(e.what()));
    } catch (const std::invalid_argument&) {
        throw PartyException("Invalid number format in input");
    } catch (const std::out_of_range&) {
        throw PartyException("Number out of range in input");
    }

    return *this;
}
