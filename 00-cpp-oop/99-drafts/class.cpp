#include<iostream>
using namespace std;
class Circle
{
    public:
     Circle();

     Circle(int x1,int y1,int *t1);
     Circle(Circle& p);
     ~Circle();
     void SetRadius(int*t);
     int GetRadius() const;

    private:
     int* t;
     int x, y;
};
Circle::Circle(int x1, int y1, int* t1)
{
    t= new int ;
if(t1 != NULL)
x = x1;
y = y1;
cout << t1<<"\n";
}
Circle::~Circle()
{
cout<<t<<"\n";
if(t != NULL)
delete t;
}
Circle::Circle(Circle&p)
{
    t= new int;
if(t != NULL)
x= p.x;
y = p.y;
cout <<t<<"\n";
}
void Circle::SetRadius(int*t)
{
    
}

