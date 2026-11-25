#include <iostream>
#include <cstring>
using namespace std;

class Person 
{
private:
    char name[20];
    int age;
    int gender;
public:
    Person() {
        strcpy(name, "未知");
        age = 0;
        gender = 1;
    }
    Person(const char Name[], int Age) {
        strcpy(name, Name);
        age = Age;
        gender = 1;
    }
    Person(const char Name[], int Age, int Gender) {
        strcpy(name, Name);
        age = Age;
        gender = Gender;
    }

    void setName(const char Name[]) { strcpy(name, Name); }
    char* getName() { return name; }
    void setAge(int Age) { age = Age; }
    int getAge() { return age; }
    void setGender(int Gender) { gender = Gender; }
    
    const char* getGender() { 
        if(gender == 1) return "男";
        else return "女";
    }
};

class Student : public Person
{
private:
    char stdID[20];
    int banji;
    int initscore;
    int major;
public:
    Student() : Person() {
        strcpy(stdID, "000");
        banji = 0;
        initscore = 0;
        major = 0;
    }
    Student(const char Name[], int Age, const char StdID[]) : Person(Name, Age) {
        strcpy(stdID, StdID);
        banji = 1;
        initscore = 60;
        major = 1;
    }
    Student(const char Name[], int Age, int Gender, const char StdID[], int Banji, int Initscore, int Major) 
        : Person(Name, Age, Gender) {
        strcpy(stdID, StdID);
        banji = Banji;
        initscore = Initscore;
        major = Major;
    }

    void setStdID(const char StdID[]) { strcpy(stdID, StdID); }
    char* getStdID() { return stdID; }
    void setBanji(int Banji) { banji = Banji; }
    int getBanji() { return banji; }
    void setInitscore(int Initscore) { initscore = Initscore; }
    int getInitscore() { return initscore; }
    void setMajor(int Major) { major = Major; }
    int getMajor() { return major; }
};

class Teacher : public Person
{
private:
    char WorkID[20];
    int department;
    int salary;
public:
    Teacher() : Person() {
        strcpy(WorkID, "000");
        department = 0;
        salary = 0;
    }
    Teacher(const char Name[], int Age, const char WorkID[]) : Person(Name, Age) {
        strcpy(this->WorkID, WorkID); 
        department = 1;
        salary = 3000;
    }
    Teacher(const char Name[], int Age, int Gender, const char WorkID[], int Department, int Salary) 
        : Person(Name, Age, Gender) {
        strcpy(this->WorkID, WorkID);
        department = Department;
        salary = Salary;
    }

    void setWorkID(const char WorkID[]) { strcpy(this->WorkID, WorkID); }
    char* getWorkID() { return WorkID; }
    void setDepartment(int Department) { department = Department; }
    int getDepartment() { return department; }
    void setSalary(int Salary) { salary = Salary; }
    int getSalary() { return salary; }
};

class School
{
private:
    Teacher t1, t2;
    Student s1, s2, s3, s4, s5;
public:
    School() {
        cout << "--- School 无参构造函数被调用 ---" << endl;
    }
    School(Teacher T1, Teacher T2) : t1(T1), t2(T2) {
        cout << "--- School 带2个老师参数的构造函数被调用 ---" << endl;
    }
    School(Teacher T1, Teacher T2, Student S1, Student S2, Student S3, Student S4, Student S5)
        : t1(T1), t2(T2), s1(S1), s2(S2), s3(S3), s4(S4), s5(S5) {
        cout << "--- School 带全部参数的构造函数被调用 ---" << endl;
    }

    void showSchool() {
        cout << "老师1: " << t1.getName() << " 性别:" << t1.getGender() << endl;
        cout << "老师2: " << t2.getName() << " 性别:" << t2.getGender() << endl;
        cout << "学生1: " << s1.getName() << " 性别:" << s1.getGender() << endl;
        cout << "学生2: " << s2.getName() << " 性别:" << s2.getGender() << endl;
        cout << "学生3: " << s3.getName() << " 性别:" << s3.getGender() << endl;
        cout << "学生4: " << s4.getName() << " 性别:" << s4.getGender() << endl;
        cout << "学生5: " << s5.getName() << " 性别:" << s5.getGender() << endl;
    }
};

int main()
{
    system("chcp 65001 >nul"); 
    
    Student s1("张三", 20, 1, "2023001", 1, 90, 1);
    cout << "学生姓名：" << s1.getName() << endl;
    cout << "学生年龄：" << s1.getAge() << endl;
    cout << "学生性别：" << s1.getGender() << endl;
    cout << "学生学号：" << s1.getStdID() << endl;
    cout << "学生班级：" << s1.getBanji() << endl;
    cout << "学生初始成绩：" << s1.getInitscore() << endl;
    cout << "学生专业：" << s1.getMajor() << endl;
    cout << endl;

    Teacher t1("李四", 35, 1, "T2023001", 1, 8000);
    cout << "教师姓名：" << t1.getName() << endl;
    cout << "教师年龄：" << t1.getAge() << endl;
    cout << "教师性别：" << t1.getGender() << endl;
    cout << "教师工号：" << t1.getWorkID() << endl;
    cout << "教师部门：" << t1.getDepartment() << endl;
    cout << "教师薪资：" << t1.getSalary() << endl;
    cout << endl;

    Teacher tt1("王老师", 40, 1, "T01", 2, 15000);
    Teacher tt2("李老师", 35, 0, "T02", 2, 12000);
    
    Student st1("学生1", 18, 1, "S01", 1, 85, 1);
    Student st2("学生2", 19, 0, "S02", 1, 88, 1);
    Student st3("学生3", 18, 1, "S03", 2, 90, 2);
    Student st4("学生4", 20, 0, "S04", 2, 92, 2);
    Student st5("学生5", 18, 1, "S05", 3, 95, 3);

    cout << "=== 测试 School 三个构造函数 ===" << endl;
    
    School sc1;
    School sc2(tt1, tt2);
    School sc3(tt1, tt2, st1, st2, st3, st4, st5);
    
    cout << "\n=== 打印 sc3 的数据 ===" << endl;
    sc3.showSchool();

    return 0;
}