#include<iostream>
#include<string>
#include<vector>
 
using namespace std;

class Product {
public:
	void operator+(int value) {

	}

	void operator+(Product p2) {

	}

	explicit operator int() {
		return 0;
	}

	explicit operator string() {
		return "";
	}

	float operator()(int a, int b) {
		return 0;
	}
};

void operator+(int value, Product p) {

}

class Professor {
	string name;
private:
	Professor(){}
public:
	Professor(string name) :name(name) {

	}

	string getName() {
		return this->name;
	}
};

//handling student grades
class Person {

};

class Course {
	string name;
	Professor prof;
	string schedule;
public:
	Course() :prof("") {

	}
	Course(string courseName, string profName)
		:prof(profName), name(courseName) {
		this->schedule = "";
	}

	//Course(string courseName, Professor prof)
	//	:prof(prof.getName()) {
	//	this->name = courseName;
	//}

	Course(string courseName, Professor prof)
		:prof(prof) {
		this->name = courseName;
	}
};

class Grade {
	int value;
	Course course;
public:
	Grade() {

	}
	Grade(int grade, string courseName, string profName)
		:course(courseName, profName)
	{
		this->value = grade;
	}
};


class Student {
	string name;
	//int noGrades = 0;
	//Grade** grades = nullptr;
	vector<Grade> grades;
public:
	Student() {

	}

	Student(string studentName, int noInitialGrades) {
		this->name = studentName;
		this->grades.assign(noInitialGrades,Grade());
	}
};




int main() {

	Product p;
	Product p2;
	p + 5;
	5 + p;
	p + p2;

	int vb = (int)p;
	string name = (string)p;
	float averagePrice = p(10, 15);

	Student s;
	Student john("John", 5);
}