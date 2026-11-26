#include <iostream>
#include <string>
using namespace std;

class Warehouse {
	const string companyName;
	string productName = "";
	string* storageLocations = nullptr;
	int noLocations = 0;
	int totalStock = 0;
	static int TOTAL_PRODUCTS;
public:
	void setLocations(string* locations, int no) {
		if (locations == nullptr || no <= 0) {
			throw "Wrong input";
		}
		delete[] this->storageLocations;
		this->storageLocations = nullptr;
		this->storageLocations = new string[no];
		for (int i = 0; i < no; i++) {
			this->storageLocations[i] = locations[i];
		}
		this->noLocations = no;
	}

	Warehouse(string company, string product,
		string* locations, int no, int totalStock)
		:companyName(company), totalStock(totalStock),
		productName(product)
	{
		//this->companyName = company;
		//this->productName = product;
		this->setLocations(locations, no);
	}

	~Warehouse() {
		delete[] this->storageLocations;
		this->storageLocations = nullptr;
	}

	//copy ctor
	Warehouse(Warehouse& w)
		:companyName(w.companyName), 
		productName(w.productName) 
	{
		this->totalStock = w.totalStock;
		this->setLocations(w.storageLocations, w.noLocations);
	}

	//move constructor
	Warehouse(Warehouse&& w):companyName(w.companyName) {
		this->productName = w.productName;
		this->totalStock = w.totalStock;
		this->storageLocations = w.storageLocations;
		this->noLocations = w.noLocations;
		w.storageLocations = nullptr;
		w.noLocations = 0;
	}

	void operator=(const Warehouse& w) {
		//NEVER
		//this->companyName = w.companyName;

		if (this == &w) {
			return;
		}

		this->productName = w.productName;
		this->totalStock = w.totalStock;
		this->setLocations(w.storageLocations, w.noLocations);
	}

	//move operator =
	void operator=(Warehouse&& w) {
		this->productName = w.productName;
		this->totalStock = w.totalStock;
		this->storageLocations = w.storageLocations;
		this->noLocations = w.noLocations;
		w.storageLocations = nullptr;
		w.noLocations = 0;
	}
};

int Warehouse::TOTAL_PRODUCTS = 0;

int main() {

	string locations[] = { "Bucharest", "Ploiesti", "Brasov" };
	int numbers[] = { 10, 20, 34 };
	char name[] = "Test";

	Warehouse w("Lenovo", "X21", locations, 3, 1000);
	string newLocations[] = { "Paris", "Berlin" };
	w.setLocations(newLocations, 2);

	//copy ctor
	Warehouse w2 = w;
	Warehouse w3(w);

	//operator =
	w2 = w;
	w = w;

	//move ctor
	Warehouse w4 = std::move(w3);
	Warehouse w5(std::move(w3));

	//move operator =


}