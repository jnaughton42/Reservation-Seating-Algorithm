#include "cafe.h"

void cafe::sortTable() {
	// uses bubbleSort to sort from smallest to biggest 
	int sortLength = static_cast<int>(tableVec.size());
	for (auto j = sortLength; j > 0; j--) {
		for (auto i = 0; i < j - 1; i++) {
			if (tableVec[i + 1]->getSize() < tableVec[i]->getSize()) {
				//swap
				shared_ptr<table> temp = tableVec[i];
				tableVec[i] = tableVec[i + 1];
				tableVec[i + 1] = temp;
			}
		}
		sortLength--;
	}
}


void cafe::push_back_table(shared_ptr<table> tablePtr) {
	tableVec.push_back(tablePtr);
}


void cafe::push_back_party(shared_ptr<party> partyPtr) {
	partyVec.push_back(partyPtr);
}


void cafe::push_back_reservation(shared_ptr<reservation> reservationPtr) {
	resVec.push_back(reservationPtr);
}


void cafe::erase_reservation(int pos) {
	resVec.erase(resVec.begin() + pos);
}


vector<shared_ptr<table>>& cafe::getTableVec() {
	return tableVec;
}


vector<shared_ptr<party>>& cafe::getPartyVec() {
	return partyVec;
}


vector<shared_ptr<reservation>>& cafe::getReservationVec() {
	return resVec;
}
