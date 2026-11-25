#include<iostream>
#include<cmath>
#include<cstdlib>   
using namespace std;

class Point
{
private:
    float x,y;
public:
    void initPoint(float X, float Y)
    {
        x = X;
        y = Y;
    }
    void setX(float X) { x = X; }
    float getX()
    {
        return x;
    }
    void setY(float Y) { y = Y; }
    float getY() { return y; }

    void moveTo(float X,float Y) {
        x = X;
        y = Y;
    }
    void moveTo(Point p) {
        x = p.getX();
        y = p.getY();
    }
};

class Circle:protected Point
{
public:
    float radius;
    void initCircle(float X, float Y, float Radius) {
        initPoint(X, Y);
        radius = Radius;
    }
    void setCenter(float X, float Y) {
        setX(X);
        setY(Y);
    }
    void setRadius(float Radius) { radius = Radius; }
    float getRadius() { return radius; }
    void setX(float X) { Point::setX(X); }
    float getX()
    {
        return Point::getX();
    }
    void setY(float Y) { Point::setY(Y); }
    float getY() { return Point::getY(); }
    void moveTo(Point p) { Point::moveTo(p); }
};

int main()
{
    system("chcp 65001 >nul"); 
    Circle c1;
    c1.initCircle(0.0f, 0.0f, 10.0f);
    c1.setX(1.0f);
    c1.setY(1.0f);
    c1.setCenter(1.0f, 2.0f);
    c1.setRadius(11.0f);
    cout << "c1的圆心位置:" << c1.getX() << "," << c1.getY() << endl;
    cout << "c1的半径:" << c1.getRadius() << endl;

    Point p1;
    p1.initPoint(3.0f, 4.0f);
    c1.moveTo(p1);

    cout << "c1的圆心位置:" << c1.getX() << "," << c1.getY() << endl;
    cout << "c1的半径:" << c1.getRadius() << endl;

    return 0;
}
