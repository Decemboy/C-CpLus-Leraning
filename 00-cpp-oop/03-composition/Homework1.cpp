#include <iostream>
#include <cmath>
using namespace std;

class Juxing {
public:
    double w, h;
    Juxing(double w1 = 0, double h1 = 0);
};

class Circle {
public:
    double r;
    Circle(double r1 = 0);
};

class Cstudent_HZ {
public:
    double x, y;
    Juxing jux[2];
    Circle circles[2];

    Cstudent_HZ(double x1, double y1, Juxing r1, Juxing r2, Circle c1, Circle c2);
    Cstudent_HZ(Cstudent_HZ& other);

    void Move(char key);
    void printing();
    double getDistance(Cstudent_HZ other);
    void getMove(Cstudent_HZ& other);
};

Juxing::Juxing(double w1, double h1) : w(w1), h(h1) {}

Circle::Circle(double r1) : r(r1) {}

Cstudent_HZ::Cstudent_HZ(double x1, double y1, Juxing r1, Juxing r2, Circle c1, Circle c2)
    : x(x1), y(y1), jux{r1, r2}, circles{c1, c2} {}

Cstudent_HZ::Cstudent_HZ(Cstudent_HZ& other)
    : x(other.x), y(other.y), jux{other.jux[0], other.jux[1]}, circles{other.circles[0], other.circles[1]} {}

void Cstudent_HZ::Move(char key) {
  if (key == 'w' || key == 'W')
    y = y + 1;
  else if (key == 's' || key == 'S')
    y = y - 1;
  else if (key == 'a' || key == 'A')
    x = x - 1;
  else if (key == 'd' || key == 'D')
    x = x + 1;
}

void Cstudent_HZ::printing() {
    cout << "position: (" << x << ", " << y << ")"<<"\n";
    cout << "jux_wide: " << jux[0].w <<  "circles: " << circles[0].r <<"\n";
}

double Cstudent_HZ::getDistance(Cstudent_HZ other) {
    double dx = x - other.x;
    double dy = y - other.y;
    return sqrt(dx * dx + dy * dy);
}

void Cstudent_HZ::getMove(Cstudent_HZ& other) {
    char input;
    cout << "wsad ctr_A,WASD ctr_B,q end" <<"\n";
    
    while (1) {
      cin >> input;
      if (input == 'q' || input == 'Q') break;

      if (input == 'w' || input == 's' || input == 'a' || input == 'd') {
        Move(input);
        cout << "A_Move: ";
        printing();
      } else if (input == 'W' || input == 'S' || input == 'A' || input == 'D') {
        other.Move(input);
        cout << "B_Move: ";
        other.printing();
      } else {
        continue;
      }

        cout << "A,B_distance: " << getDistance(other) << "\n";
    }
}

int main() {
    Juxing r1(10, 20), r2(5, 5);
    Circle c1(2), c2(1);

    Cstudent_HZ robotA(0, 0, r1, r2, c1, c2);
    Cstudent_HZ robotB = robotA;

    robotA.getMove(robotB);

    return 0;
}