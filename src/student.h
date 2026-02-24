#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
private:
    int id;
    std::string name;
    int age;
    double score;

public:
    Student();

    // （不包含 id，因为 id 是自增的）
    Student(const std::string& name, int age, double score);

    
    Student(int id, const std::string& name, int age, double score);

    // Getter 方法（供后续使用）
    int getId() const;
    std::string getName() const;
    int getAge() const;
    double getScore() const;

    // Setter 方法
    void setName(const std::string& name);
    void setAge(int age);
    void setScore(double score);
};

#endif
