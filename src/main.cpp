#include <iostream>
#include <string>
#include <sstream>
#include "database.h"
using namespace std;

// 全局数据库对象（也可以在 main 中定义并传递给函数，这里简化）
Database db("data/student.db");

// 回调函数：用于打印 SELECT 查询的每一行结果
int printStudentCallback(void* data, int argc, char** argv, char** colName) {
    for (int i = 0; i < argc; i++) {
        cout << colName[i] << ": " << (argv[i] ? argv[i] : "NULL") << "\t";
    }
    cout << endl;
    return 0;  // 0 表示继续
}

// 显示菜单
void showMenu() {
    cout << "\n===== Student DB =====" << endl;
    cout << "1. Add student" << endl;
    cout << "2. Delete student" << endl;
    cout << "3. Update student" << endl;
    cout << "4. List students" << endl;
    cout << "0. Exit" << endl;
    cout << "Choose: ";
}

// 添加学生:从用户输入读取信息，构造insert语句并执行
void addStudent() {
    string name;
    int age;
    double score;
    cout << "Enter name: ";
    cin >> name;
    cout << "Enter age: ";
    cin >> age;
    cout << "Enter score: ";
    cin >> score;

    stringstream sql;
    sql << "INSERT INTO student (name, age, score) VALUES ('"
        << name << "', " << age << ", " << score << ");";
    if (db.execute(sql.str())) {
        cout << "Student added successfully." << endl;
    } else {
        cout << "Failed to add student." << endl;
    }
}

// 删除学生
void deleteStudent() {
    int id;
    cout << "Enter student ID to delete: ";
    cin >> id;
    stringstream sql;
    sql << "DELETE FROM student WHERE id = " << id << ";";
    if (db.execute(sql.str())) {
        cout << "Student deleted (if existed)." << endl;
    } else {
        cout << "Failed to delete student." << endl;
    }
}

// 更新学生
void updateStudent() {
    int id;
    string name;
    int age;
    double score;
    cout << "Enter student ID to update: ";
    cin >> id;
    cout << "Enter new name: ";
    cin >> name;
    cout << "Enter new age: ";
    cin >> age;
    cout << "Enter new score: ";
    cin >> score;
    stringstream sql;
    sql << "UPDATE student SET name='" << name << "', age=" << age
        << ", score=" << score << " WHERE id=" << id << ";";
    if (db.execute(sql.str())) {
        cout << "Student updated (if existed)." << endl;
    } else {
        cout << "Failed to update student." << endl;
    }
}

// 列出所有学生
void listStudents() {
    string sql = "SELECT id, name, age, score FROM student;";
    cout << "Student list:" << endl;
    if (!db.query(sql, printStudentCallback, nullptr)) {
        cout << "Query failed." << endl;
    }
}

int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                deleteStudent();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                listStudents();
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice, try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
