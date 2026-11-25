#include<iostream>
using namespace std;   
#include<cmath>
class student 
{
private:
 static int n;
public:
 int age;
 const int sno;
 student():sno(5)
 { age = 1;
   n = 3;
 }
 static void getn() { n++;
    cout<<n<<"\n";
 }
 void show() { cout<<age<<"\n"; }
};
int student::n = 6;
class Point
{
private:
    int x, y;
public:
    Point(int x1, int y1) : x(x1), y(y1) 
    {

    }
    int getX() 
    { 
        return x; 
    }
    int getY() 
    { 
        return y; 
    }
    //友元函数：
    friend float distance(Point p1, Point p2);
};

float distance(Point p1, Point p2) 
{
    float d;
    d=pow((p1.x - p2.x), 2.0) + pow((p1.y - p2.y), 2.0);
    return sqrt(d);
}
int main()
{
    const Point p1(1, 1),p2(2, 2);
    cout << "Distance: " << distance(p1, p2) << "\n";
    return 0;
}