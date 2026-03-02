#ifndef TABLE_H
#define TABLE_H

#include <memory>
using namespace std;

class reservation;

class table {
	int size;
	bool reserved = false;

public:
	//constructors
	inline table() {
		size = 0;
		reserved = false;
	}
	inline table(int s) {
		if (s < 1) { throw invalid_argument("ERROR: Size must be greater than 0"); }
		size = s;
	}

	//getters
	int inline getSize() const { return size; }
	bool inline getReserved() const { return reserved; }

	//setters
	void inline setSize(int s) {
		if (s < 1) { throw invalid_argument("ERROR: Size must be greater than 0"); }
		size = s; 
		return;
	}
	void inline setReserved(bool r) { reserved = r; return; }
};

#endif
