#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <string>
#include "cafe.h"
using namespace std;

int version = 0;
#define DEBUG 0

//Function for finding where a given party or table ptr is in their respective vectors in caf
template <typename T>
int findIndex(cafe &caf, shared_ptr<T> &TPtr, vector<shared_ptr<T>> &TVector){
    for (int i = 0; i < TVector.size(); i++){
        if (TVector[i] == TPtr){
            return i;
        }
    }
    return -1;
}

//Function called to check whether the current set of reservations is the best so far, and if it is, to store it in bestSeating
void updateBestSeating(cafe &caf, vector<vector<int>> &bestSeating, int &bestSum){
    //Aliases
    vector<shared_ptr<party>> &parties = caf.getPartyVec();
    vector<shared_ptr<table>> &tables = caf.getTableVec();
    vector<shared_ptr<reservation>> &resVec = caf.getReservationVec();
    //Calculate total unused seats with current set of reservations
    int curSum = 0;
    for (int j = 0; j < tables.size(); j++) {
        curSum += tables[j]->getSize();
    }
    for (int j = 0; j < resVec.size(); j++) {
        curSum -= resVec[j]->getParty()->getSize();
    }
    //If it's less than the previous best, make this set the new best
    if (curSum < bestSum) {
        bestSeating.clear();
        for (int j = 0; j < resVec.size(); j++) {
            //Aliases
            vector<shared_ptr<table>> &resTableVec = resVec[j]->getTables();
            shared_ptr<party> &partyPtr = resVec[j]->getParty();
            shared_ptr<table> &tablePtr1 = resTableVec[0];
            shared_ptr<table> &tablePtr2 = resTableVec[resTableVec.size() - 1];
            //find the index of each pointer in their respective vectors in caf
            int partyInd = findIndex(caf, partyPtr, parties);
            int tableInd1 = findIndex(caf, tablePtr1, tables);
            int tableInd2 = findIndex(caf, tablePtr2, tables);
            //Push indices to bestSeating vector and update the bestSum for the new set
            if (resTableVec.size() == 1) {
                bestSeating.push_back({ partyInd, tableInd1 });
            }
            else {
                bestSeating.push_back({ partyInd, tableInd1, tableInd2 });
            }
        }
        bestSum = curSum;
    }
    return;
}

// The return value indicates whether all parties were successfully accommodated.
bool reserve_table(cafe& caf, vector<vector<int>>& bestSeating, int& bestSum, const int size_length) {
    if (size_length < 1) {
        // There are no more parties to accommodate!
        return true;
    }

    shared_ptr<party>& curParty = caf.getPartyVec()[size_length - 1];
    vector<shared_ptr<table>>& tables = caf.getTableVec();
    vector<shared_ptr<reservation>>& resVec = caf.getReservationVec();
    const int size = curParty->getSize();
#if DEBUG
    cout << "Hello!  I see you have a party of " << size << endl;
#endif
    //reserve the table with the smallest remainder for the party
    for (int i = 0; i < tables.size(); i++) {
        if (tables[i]->getReserved() == false && tables[i]->getSize() >= size) {
            caf.push_back_reservation(make_shared<reservation>(tables[i], curParty));
#if DEBUG
            cout << "Your party of " << size << " is assigned to table " << i + 1 << endl;
#endif
            // Ultimately, success depends on whether all other parties can be accommodated.
            if (reserve_table(caf, bestSeating, bestSum, size_length - 1)) {
                return true;
            }
            else { //if the recursive branch with this reservation failed, store if its the best set of reservations, then undo the reservation
                if (version < 2) {updateBestSeating(caf, bestSeating, bestSum);}
                caf.erase_reservation(resVec.size() - 1);
                //Since this algorithm is greedy, we will only try the available table that leaves the least unused seats
                return false;
            }
        }
    }

    // Find a free table, regardless of size.
    for (int i = 0; i < tables.size(); i++) {
        if (tables[i]->getReserved() == false) {
            int assigned = i;
            // Now find a second free table.
            for (int j = i + 1; j < tables.size(); j++) {
                // The two tables, when put together, must seat the entire party.
                if (tables[j]->getReserved() == false && j != assigned && tables[assigned]->getSize() + tables[j]->getSize() >= size) {
                    int also_assigned = j;
                    vector<shared_ptr<table>> twoTables = { tables[assigned], tables[also_assigned] };
                    //When a valid combination is found, reserve the tables
                    resVec.push_back(make_shared<reservation>(twoTables, curParty));
#if DEBUG
                    cout << "Your party of " << size << " is assigned to tables " << assigned + 1
                        << " and " << also_assigned + 1 << endl;
#endif
                    if (reserve_table(caf, bestSeating, bestSum, size_length - 1)) {
                        return true;
                    }
                    else { //If this reservation failed, store if its the best set of reservations, then undo the reservation
                        if (version < 2) {updateBestSeating(caf, bestSeating, bestSum);}
                        caf.erase_reservation(resVec.size() - 1);
                    }
                }
            }
        }
    }
#if DEBUG
    cout << "We don't have any tables big enough for your party of " << size << ".  Sorry!\n";
#endif
    return false;
}

void splitTables(const string& s, char delimiter, cafe& caf) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    // Read from stream until delimiter, adding each part to tokens vector
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    for (int i = 0; i < tokens.size(); i++) {
        caf.push_back_table(make_shared<table>(stoi(tokens[i])));
    }
    return;
}

void readFile(istream& file, cafe& caf) {
    string line;
    getline(file, line);
    //Get the first line of table data
    splitTables(line, ',', caf);
    //Go through file line by line making each line a party
    while (!file.eof()) {
        getline(file, line);
        shared_ptr<party> p = make_shared<party>();
        *p = line;
        caf.push_back_party(p);
    }
    return;
}

int main()
{
    cafe caf;
    int bestSum = 2147483647;
    string fileName;
    ifstream file;
    cout << "Enter file name: ";
    cin >> fileName;
    file.open(fileName);
    if (!file) {
        cout << "invalid file name";
        return -1;
    }
    //Read and store the file data
    readFile(file, caf);
    //Sort the tables so that the smallest table is always examined first
    caf.sortTable();
    
    //Allows user to choose how much info is outputted in case of efficiency issues
    cout << "0: All features (least efficient)\n1: Does not output wait time for next party\n2: Only outputs if all parties are seated (barebones)\nPick a version: ";
    cin >> version;
    if (version > 2 || version < 0 || !version){version = 0;}
    
    //Vector to store best set of reservations (least seats unused)
    vector<vector<int>> bestSeating;

    //Aliases for conciseness
    const vector<shared_ptr<table>>& tableVec = caf.getTableVec();
    const vector<shared_ptr<reservation>>& resVec = caf.getReservationVec();
    vector<shared_ptr<party>>& partyVec = caf.getPartyVec();

    //Output table data
    cout << "Here are the table capacities:\n";
    for (int i = 0; i < tableVec.size(); i++) {
        cout << "Table " << i + 1 << " seats " << tableVec[i]->getSize() << " people.\n";
    }

    //Call recursive reserve_table function to attempt to seat all parties
    const int party_size_length = caf.getPartyVec().size();
    if (reserve_table(caf, bestSeating, bestSum, party_size_length)) {
        //If successful, output table assignments
        cout << "\nHere are the final table assignments:\n";
        for (int i = 0; i < tableVec.size(); i++) {
            if (tableVec[i]->getReserved() == false) {
                cout << "Table " << i + 1 << " is not assigned to anyone.\n";
            }
            else {
                //Find the index of the reservation that the table is in
                int resIndex;
                for (int j = 0; j < resVec.size(); j++) {
                    vector<shared_ptr<table>>& resTabVec = resVec[j]->getTables();
                    if ((resTabVec[0] == tableVec[i]) || (resTabVec[resTabVec.size() - 1] == tableVec[i])) {
                        resIndex = j;
                        break;
                    }
                }
                const shared_ptr<party>& curParty = resVec[resIndex]->getParty();
                cout << "Table " << i + 1 << " is assigned to party: " << curParty->getName() <<
                    ", which is a party of size " << curParty->getSize() << endl;
            }
        }
    }
    else {
        cout << "\nThe parties could not all be accommodated.\n";
        if (version == 2) {return 0;}
        cout << "Outputting best seating configuration: \n";
        //boolean vectors to represent the state of parallel parties and tables
        vector<bool> partiesSeated(partyVec.size(), false);
        vector<bool> tablesUsed(tableVec.size(), false);
        //Output the best set of reservations and accordingly update boolean vectors
        for (int i = 0; i < bestSeating.size(); i++) {
            partiesSeated[bestSeating[i][0]] = true;
            shared_ptr<party> &curPartyPtr = partyVec[bestSeating[i][0]];
            cout << "party: " << curPartyPtr->getName() << ", which is a party of size " 
                << curPartyPtr->getSize() << ", is seated at table(s): ";
            for (int j = 0; j < bestSeating[i].size() - 1; j++) {
                tablesUsed[bestSeating[i][j + 1]] = true;
                cout << bestSeating[i][j + 1] + 1;
                if ((j == 0) && (bestSeating[i].size() == 3)){ cout << " & "; }
            }
            cout << endl;
        }
        //Output all unseated parties and find the index of the first party that couldn't be seated
        int firstUnseated = 2147483647;
        for (int i = 0; i < partiesSeated.size(); i++){
            if (partiesSeated[i] == false){
                if (i < firstUnseated) {firstUnseated = i;}
                cout << "party: " << partyVec[i]->getName() << ", which is a party of size " 
                    << partyVec[i]->getSize() << ", could not be seated" << endl;
            }
        }
        if (version != 0){return 0;}
        shared_ptr<party> firstUnseatedPtr = partyVec[firstUnseated];
        //While there are still tables being used, free up tables based on party's wait time 
        //until there is enough room for the first unseated party
        while(true){
            int leastTime = 2147483647;
            bool allFalse = true;
            //Find the soonest time a party will be done among the currently seated parties
            for (int i = 0; i < bestSeating.size(); i++){
                if (partiesSeated[bestSeating[i][0]] == true){
                    int partyTime = partyVec[bestSeating[i][0]]->getTime();
                    if (partyTime < leastTime){leastTime = partyTime;} 
                }
            }
            //Set all parties that will be done in that time to unseated and set their tables to unused
            for (int i = 0; i < bestSeating.size(); i++){
                int partyTime = partyVec[bestSeating[i][0]]->getTime();
                if (partyTime == leastTime){
                    partiesSeated[bestSeating[i][0]] = false;
                    tablesUsed[bestSeating[i][1]] = false;
                    tablesUsed[bestSeating[i][bestSeating[i].size() - 1]] = false;
                }
            }
            //Check if there are any combinations of either one or two tables among the unused tables
            //that can accommodated the first unseated party
            for (int i = 0; i < tableVec.size(); i++){
                if (tablesUsed[i] == false){ 
                    shared_ptr<table> table1 = tableVec[i];
                    if (table1->getSize() >= firstUnseatedPtr->getSize()){
                        cout << "party: " << firstUnseatedPtr->getName() << " can be seated in " << leastTime
                            << " minutes at table " << i + 1 << endl;
                        return 0;
                    }
                    for (int j = i + 1; j < tableVec.size(); j++){
                        if (tablesUsed[j] == false){
                            shared_ptr<table> table2 = tableVec[j];
                            if (table1->getSize() + table2->getSize() >= firstUnseatedPtr->getSize()){
                                cout << "party: " << firstUnseatedPtr->getName() << " can be seated in " << leastTime
                                    << " minutes at tables " << i + 1 << " & " << j + 1 << endl;
                                return 0;
                            }
                        }
                    }
                }
            }
            //If there are still tables being used, continue the loop, otherwise break
            for (int i = 0; i < tablesUsed.size(); i++){
                if (tablesUsed[i] == true) {allFalse = false; break;}
            }
            if (allFalse == true){
                break;
            }
        }
        //Since all tables are open and no combinations worked, it is not possible to seat the party
        cout << "party: " << firstUnseatedPtr->getName() << " is too big to seat" << endl;
    }
    return 0;
}
