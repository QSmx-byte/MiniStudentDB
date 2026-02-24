#include "student.h"

Student::Student() : id(0), name(""), age(0), score(0.0) {}

Student::Student(const std::string& name, int age, double score)
    : id(0), name(name), age(age), score(score) {}

Student::Student(int id, const std::string& name, int age, double score)
    : id(id), name(name), age(age), score(score) {}

int Student::getId() const { return id; }
std::string Student::getName() const { return name; }
int Student::getAge() const { return age; }
double Student::getScore() const { return score; }

void Student::setName(const std::string& n) { name = n; }
void Student::setAge(int a) { age = a; }
void Student::setScore(double s) { score = s; }
