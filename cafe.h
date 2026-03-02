#pragma once
#include "reservation.h"
#include <vector>
#include <memory>
using namespace std;

class cafe
{
public:
	void sortTable();
	// this function sorts the table from least to most seats

	void push_back_table(shared_ptr<table> tablePtr);
	// push back a shared table pointer into the table vector

	void push_back_party(shared_ptr<party> partyPtr);
	// push back a shared party pointer to the party vector

	void push_back_reservation(shared_ptr<reservation> reservationPtr);
	// push back a shared reservation pointer to the reservation vector

	void erase_reservation(int pos);
	// erase the pointer and its allocated memory at pos of reservation vector

	vector<shared_ptr<table>>& getTableVec();
	// returns the address of tableVec

	vector<shared_ptr<party>>& getPartyVec();
	// returns the address of partyVec

	vector<shared_ptr<reservation>>& getReservationVec();
	// returns the address of resVec

private:
	vector<shared_ptr<table>> tableVec;
	vector<shared_ptr<party>> partyVec;
	vector<shared_ptr<reservation>> resVec;

};
