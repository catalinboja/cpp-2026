#include <iostream>
#include <string>
using namespace std;

class Laboratory {
public:
	string name = "";
	int noOfComputers = 0;
	bool isAvailable = false;

public:
	Laboratory() {
	}

	Laboratory(string name, int noComputers)
		:name(name), noOfComputers(noComputers) {
	}

	void operator !() {
		if (this->isAvailable == true) {
			this->isAvailable = false;
		}
		else {
			this->isAvailable = true;
		}
	}

	explicit operator int() {
		return this->noOfComputers;
	}

	explicit operator string() {
		return this->name;
	}

	char& operator [](int index) {
		if (index < this->name.size()) {
			return this->name[index];
		}
		else {
			throw "Wrong index";
		}
	}

	bool operator()(int min, int max) {
		if (this->noOfComputers >= min &&
			this->noOfComputers <= max) {
			return true;
		}
		else {
			return false;
		}
	}
	//prefix
	int operator++() {
		this->noOfComputers += 1;
		return this->noOfComputers;
	}

	//post
	Laboratory operator++(int) {
		Laboratory copy = *this;
		this->noOfComputers += 1;
		return copy;
	}

	bool operator<(int value) {
		return this->noOfComputers < value;
	}

	friend bool operator>(int value, Laboratory lab);
};

//global methods
bool operator>(int value, Laboratory lab) {
	if (lab.noOfComputers < value) {
		return true;
	}
	else {
		return false;
	}
}

Laboratory operator+(int value, Laboratory lab) {
	Laboratory result = lab;
	result.noOfComputers += value;
	return result;
}

int  main() {
	Laboratory laboratory;
	Laboratory s2320("Room 2320", 27);

	//implement ! to change the status of the laboratory
	//flip the status
	!laboratory;
	if (laboratory.isAvailable) {
		cout << endl << "It's free";
	}

	int noComputers = (int) s2320;
	string name = (string) s2320;

	cout << endl << "Name: " << name;
	cout << endl << "Computers: " << (int)s2320;
	//int vb = 10 + s2320;

	//overload [] to have access to a letter in the name
	cout << endl << "First letter: " << s2320[0];
	s2320[0] = 'r';
	cout << endl << "Name: " << (string) s2320;
	//overload () to check if the laboratory has computers between a min and a max
	if (s2320(15, 40)) {
		cout << endl << "Has enough computers";
	}

	//++ post must increment the numnber of computers
	Laboratory newLab = s2320++;
	int newComputers = ++s2320;

	int vb = 10;
	int vb2 = ++vb; //vb = 11 vb2 = 11
	int vb3 = vb++; //vb = 12 vb3 = 11

	//cout << s2320; //no
	//cin >> s2320; //no
	newLab = 23 + s2320; //no
	//newLab = s2320 + 23; //yes
	if (40 > s2320) { //no
		cout << endl << "2320 has less than 40 computers";
	}
	if (s2320 < 40) { //yes
		cout << endl << "2320 has less than 40 computers";
	}

}