#include <iostream>
#include <cstring>
using namespace std;

class Cstudent_HZ {
private:
    int ID;
    char name[10];
    int age;
    int majorID;
    int grade;
    int isGraduated;

    static int totalStudents;
    static int majorCounts[30];

public:
    Cstudent_HZ(int i, const char n[], int a, int majID) {
        ID = i;
        strncpy(name, n, 9);
        age = a;
        majorID = majID;
        grade = 1;
        isGraduated = 0;

        totalStudents++;
        majorCounts[majorID]++;
    }

    void upgrade() {
        if (grade < 4) {
            grade++;
            cout << name << " upgraded to grade:" << grade << "\n";
        } else {
            cout << name << " already at the highest grade" << "\n";
        }
    }

    void changeMajor(int newID, int newMajorID) {
        if (isGraduated == 1) {
            cout << name << " already graduated and cannot change major" << "\n";
            return;
        }
        majorCounts[majorID]--;
        ID = newID;
        majorID = newMajorID;
        majorCounts[majorID]++;

        cout << "[change major] " << name << " new ID: " << ID << ", new major_ID: " << majorID << "\n";
    }

    void graduate() {
        if (isGraduated == 0) {
            isGraduated = 1;
            totalStudents--;
            majorCounts[majorID]--;
            cout << name << " graduated!" << "\n";
        } else {
            cout << name << " already graduated. Please do not operate again." << "\n";
        }
    }

    void printInformation() {
      cout << "name:" << name << " / ID:" << ID << " /major_ID:" << majorID;
      if (isGraduated == 1) {
        cout << "/graduated" << "\n";
      } else {
        cout << "/grade:" << grade << "\n";
      }
    }

    static void printStatistics() {
        cout << "total students: " << totalStudents << "\n";
        for (int i = 0; i < 30; i++) {
            if (majorCounts[i] > 0) {
                cout << "major ID " << i << " enrolled students: " << majorCounts[i] << "\n";
            }
        }
    }
};

int Cstudent_HZ::totalStudents = 0;
int Cstudent_HZ::majorCounts[30] = {0};

int main() {
    Cstudent_HZ s1(259094001, "zhangsan", 18, 0);
    Cstudent_HZ s2(259093002, "lisi", 19, 1);
    Cstudent_HZ s3(259094002, "wangwu", 18, 1);

    Cstudent_HZ::printStatistics();
    cout << "\n";
    s1.upgrade();
    s2.changeMajor(259094001, 0);
    s3.graduate();
    cout << "\n";
    s1.printInformation();
    s2.printInformation();
    s3.printInformation();
    cout << "\n";
    Cstudent_HZ::printStatistics();

    return 0;
}