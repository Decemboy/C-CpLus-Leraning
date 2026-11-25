#include <iostream>
#include<cmath>
using namespace std;
const double PI = 3.14;
class Rectangle {
private:
    double px[4];   
    double py[4];  
public:
    Rectangle(double x1, double y1, double x2, double y2,
              double x3, double y3, double x4, double y4) {
        px[0] = x1; py[0] = y1;   
        px[1] = x2; py[1] = y2;   
        px[2] = x3; py[2] = y3;   
        px[3] = x4; py[3] = y4;   
    }
    double width() {
        double w = fabs(px[1] - px[0]);
        return w;
    }
    double height() {
        double h = fabs(py[3] - py[0]);
        return h;
    }
    double area() {
        return width() * height();
    }
    double perimeter() {
        return 2 * (width() + height());
    }
    void output() {
        cout << "four points: ";
        for (int i = 0; i < 4; i++) {
            cout << "(" << px[i] << "," << py[i] << ") ";
        }
        cout << endl;
        cout << " perimeter=" << perimeter() << " area=" << area() << endl;
    }
    void move(double dx, double dy) {
        for (int i = 0; i < 4; i++) {
            px[i] += dx;
            py[i] += dy;
        }
    }

};

class Circle {
private:
    double x, y;        
    double r;      
public:
    Circle(double x1 = 0, double y1 = 0, double r1 = 0) : x(x1), y(y1), r(r1) 
    { 
        
    }
    double area() {
        return PI * r * r;
    }
    double perimeter() {
        return 2 * PI * r;
    }
    void output() {
        cout << "Circle center(" << x << "," << y << ")"
             << " r=" << r
             << " perimeter=" << perimeter()
             << " area=" << area() << endl;
    }
    void move(double dx, double dy) {
        x += dx;
        y += dy;
    }
    void r_change(double factor) {
        r*= factor;
    }
};
class Scene {
private:
    Rectangle rec1;
    Rectangle rec2;
    Circle cir1;
    Circle cir2;
public:
    Scene(): rec1(0, 3, 4, 3, 4, 0, 0, 0),rec2(10, 5, 12, 5, 12, 0, 10, 0),cir1(0, 10, 1),cir2(5, 5, 2.5)
    {  

    }
    void range(int i, double factor) {
        if (i == 3) cir1.r_change(factor);
        else if (i == 4) cir2.r_change(factor);
    }
    void move(int i, double dx, double dy) {
        if (i == 1)      rec1.move(dx, dy);
        else if (i == 2) rec2.move(dx, dy);
        else if (i == 3) cir1.move(dx, dy);
        else if (i == 4) cir2.move(dx, dy);
    }
    void outputAll() {
        cout << "all models" << endl;
        cout << "[1] "; rec1.output();
        cout << "[2] "; rec2.output();
        cout << "[3] "; cir1.output();
        cout << "[4] "; cir2.output();
    }
};
int main() {
    Scene scene;
    cout << "before operations" << "\n";
    scene.outputAll();
    scene.range(3, 2.0);    
    cout << "\n";   
    cout << "after operations [1]" << "\n";
    scene.move(1, 5, -2);
    scene.outputAll();
    return 0;
}