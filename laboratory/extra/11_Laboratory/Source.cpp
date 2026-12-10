#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Person {
	string name;
};

class Proffesor {
	string name;
public:
	Proffesor(string name) :name(name) {

	}
};

class Course {
	string name;
	float minPoints;
	Proffesor prof;	//has-a relation 1:1
public:
	Course():prof("John Doe") {

	}
	Course(string courseName, float points,
		string profName)
		:prof(profName), minPoints(points), name(courseName){

	}

	Course(string courseName, Proffesor prof)
		:prof(prof), name(courseName) {
		this->minPoints = 1;
	}

	string getName() {
		return this->name;
	}
};

class Grade {
	int value;
	string comments;
	Course course; // has-a 1:1
public:
	Grade(string courseName, Proffesor prof, int value = 0)
		:course(courseName, prof)
	{
		this->value = value;
	}

	friend void operator<<(ostream& c, Grade& g);
};

void operator<<(ostream& c, Grade& g) {
	c << endl << g.value << " - " << g.course.getName();
}

class Student {
	string name;
	string faculty;
	//has-a 1:M
	int noOfGrades = 0;
	//version 1 - works ONLY if you have the Grade default ctor
	//Grade gradesV1[100];
	//version 2 - - works ONLY if you have the Grade default ctor
	//Grade* gradesV2 = nullptr;
	//version 3
	Grade** gradesV3 = nullptr;

	//version 4
	vector<Grade> gradesV4;
	//version 5 
	vector<Grade*> gradesV5;

public:
	void addGrade(Grade grade) {
		Grade** newGrades = new Grade*[this->noOfGrades + 1];
		for (int i = 0; i < this->noOfGrades; i++) {
			newGrades[i] = this->gradesV3[i];
		}
		newGrades[this->noOfGrades] = new Grade(grade);
		this->noOfGrades += 1;
	}

	void addGradeV4(Grade grade) {
		this->gradesV4.push_back(grade);
	}

	friend void operator<<(ostream& console, Student& s);
};

void operator<<(ostream& console, Student& s) {
	console << "Name: " << s.name;
	console << "Grades: ";
	for (int i = 0; i < s.gradesV4.size(); i++) {
		console << s.gradesV4[i];
	}
}

int main() {
	Proffesor prof("John");
	Student student;
	student.addGradeV4(Grade("OOP", prof));
	student.addGradeV4(Grade("CTS", prof, 9));

	cout << student;

}