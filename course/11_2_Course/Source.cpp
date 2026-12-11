#include <iostream>
#include <string>
using namespace std;

//relation classes
//1. composition - has-a -> 1:1, 1:M
//2. inheritance - is-a -> 1 or multiple

//a university app

class Address {
	string streetName;
	int streetNo;
	int floor;
	string city;
	string country;
public:
	Address() {
		cout << endl << "Address default ctor";
	}
	~Address() {
		cout << endl << "Address destructor";
	}
};

class Person {
protected:
	string name = "";
	int age;
	Address address; //composition
public:
	string getName() { return this->name; }
	void setName(string newName) { this->name = newName; }
private:
	Person() {
		cout << endl << "Person default ctor";
	}
public:
	Person(string name) {
		this->name = name;
	}
	Person(string name, int age) {
		this->name = name;
		this->age = age;
	}
	Person(string name, int age, Address address)
		:address(address)
	{
		this->name = name;
		this->age = age;
	}
	~Person() {
		cout << endl << "Person destructor";
	}
};

//Student extends Person
//Student inherits Person
//Student is a sub-class of Person
//Person is extended into Student
//Person is the base/parent/super class for Student
class Student: public Person{
protected:
	string faculty;
	int year;
public:
	Student(): Person("John Doe") {
		cout << endl << "Student default ctor";
	}
	Student(string name, string faculty)
		:Person(name)
	{
		this->faculty = faculty;
	}

	Student(string name, int age, string faculty)
		:Person(name, age)
	{
		this->faculty = faculty;
	}

	Student(string name, string faculty, int year)
		: Person(name)
	{
		this->name = name;
		this->faculty = faculty;
		this->year = year;
	}

	~Student() {
		cout << endl << "Student destructor";
	}

	//overriding the base class version of setName()
	void setName(string newName) {
		if (newName.size() < 5) {
			throw "Wrong name";
		}
		//here you call the same method from Student -> infinite recursion
		//this->setName(newName);
	
		//here you call the Person version of setName
		//this->Person::setName(newName);
		this->name = newName;
	}

	void operator +=(int value) {

	}

	Student operator+(int value) {

	}

	int operator()(int min, int max) {

	}

	string operator()(string name, int a, int b) {

	}
};

class MasterStudent : public Student {
protected:
	string masterProgram;
	string masterUniversity;
public:
	MasterStudent() {
		cout << endl << "MasterStudent default ctor";
	}
	~MasterStudent() {
		cout << endl << "MasterStudent destructor";
	}
};

class PhDStudent : public MasterStudent {
protected:
	string phdThesis;
public:
	PhDStudent() {
		cout << endl << "PhDStudent default ctor";
	}
	~PhDStudent() {
		cout << endl << "PhDStudent destructor";
	}
};

class ErasmusStudent: public Student {
	string country;
};

class InternStudent : public Student {
	string company;
	int duration;
};


//overloading 
void doSomething() {

}
void doSomething(int value) {

}

class Dummy {
public:
	int* values = new int[10];
	int noValues = 10;

	void operator=(Dummy& d) {
		if (this == &d) {
			return;
		}
		delete[] this->values;
		this->values = new int[d.noValues];
		for (int i = 0; i < d.noValues; i++) {
			this->values[i] = d.values[i];
		}
	}
};

//polymorphism = overriding + overloading

int main() {
	//Person person;
	//person.name = "John Doe";
	//cout << endl << person.getName();

	Student student;
	//student.getName();
	student.setName("Alice");
	//student.name = "John";

	cout << endl << " ------------------- ";
	PhDStudent phdStudent;

	//test destructor
	cout << endl << " ------------------- Destructor";
	PhDStudent* phd = new PhDStudent();
	delete phd;
	cout << endl << " ------------------- Destructor";

	Student temp;

	//<<, >>, +, / , - , *, +=, -=, /=, *=, ++ (post pre), -- (post pre)
	//<, <=, ==, >=, >, !, [], (), cast
	
	student += 3;	//overload += to increase the year
	temp = student + 3;
	int noOfGrades = student(6, 8); //return how many grades the student has between 6 and 8
	string strangeResult = student("name", 23, 7);

	temp = temp;
}
