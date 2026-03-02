#pragma once

#include <iostream>
#include <stdexcept>

class party {

    //Overload Insertion Opperator
    friend std::fstream& operator>>(std::fstream&, party&);

public:

    //Constructor
    party(const std::string nm, const int sz, const int tm, const bool stat);
    party(const std::string nm, const int sz, const int tm);
    party();

    //Setters
    void setName(const std::string nm);
    void setSize(const int sz);
    void setTime(const int tm);
    void setStatus(const bool seat);

    //Getters
    std::string getName() const;
    int getSize() const;
    int getTime() const;
    bool getStatus() const;

    //Assignment Operator Overload
    const party& operator=(const std::string&);

private:
    std::string name;
    int size;
    int time;
    bool seated;

};

class PartyException : public std::runtime_error {
    public:
        explicit PartyException(const std::string& message) 
            : std::runtime_error(message) {}
};
