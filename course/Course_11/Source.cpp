#include <string>
#include <iostream>
#include <vector>

using namespace std;

// How to reuse classes
// Composition - "has a"
// 1. Create new classes by including existing ones as attribute
// Inheritance - Derivation - "is a"
// 2. Create new ones by extending existing ones


//1 Composition
// 1:1 composition
// 1:M composition

class Van {
	string brand;
	string licensePlates;
	int maxSpeed;
public:
	Van(string plates) : licensePlates(plates) {

	}
	Van() {

	}
};

class Driver {
	string name;
	int age;
	int experience;
public:
	Driver(string name): name(name) {

	}
};

class Package {
	string deliveryAddress;
	float weight;
	int size;
	bool isDelivered = false;
public:
	Package(string address) {
		this->deliveryAddress = address;
	}
	Package(string address, float weight, int size)
		:deliveryAddress(address), weight(weight), size(size) {

	}

	Package(const Package& p)
		:deliveryAddress(p.deliveryAddress), weight(p.weight), size(p.size) {

	}
};

class Courier {
	Driver driver;
	Van van;
	//multiple packages
	int noPackages = 0;
	//Package packagesV1[100]; //v1 - using static arrays - DEPENDS on the default ctor of Package
	//Package* packagesV2 = nullptr;	 //v2 - using a dynamic array - still DEPENDS on the default ctor of Package

	Package** packagesV3 = nullptr;
	 
	vector<Package> packagesV4;
	vector<Package*> packagesV5;


public:

	Courier():driver("John"), van() {

	}

	Courier(string name) :driver(name) {

	}

	Courier(string name, string license) :driver(name), van(license) {

	}

	Courier(Driver d, Van v) :driver(d), van(v) {

	}

	void addPackage(Package p) {
		//Package* newPackages = new Package[this->noPackages + 1];
		Package** newPackages = new Package * [this->noPackages + 1];

		for (int i = 0; i < this->noPackages; i++) {
			newPackages[i] = this->packagesV3[i];
		}

		//NOT LIKE THIS
		//newPackages[this->noPackages] = &p;

		//LIKE THIS
		newPackages[this->noPackages] = new Package(p);

		delete[] this->packagesV3;
		this->noPackages += 1;
		this->packagesV3 = newPackages;

	}

	void addPackageV4(Package p) {
		this->packagesV4.push_back(p);
	}

};

int add(int a, int b) {
	return a + b;
}

string add(string a, string b) {
	return a + b;
}

template<typename X> X addValues(X a, X b) {
	return a + b;
}

template<typename X, typename Y> X addValues2(X a, Y b) {
	return a + b;
}


int main() {
	Courier c;

	addValues<int>(2, 3);
	addValues<string>("test", "hello");

	vector<int> numbers;
	numbers.push_back(10);
	numbers.push_back(15);
	cout << endl << "Number of numbers: " << numbers.size();
	cout << endl << "1st value: " << numbers[0];
}