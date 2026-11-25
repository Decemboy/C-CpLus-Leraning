#include<iostream>
#include<cmath>
using namespace std;

class CPoint_HZ
{
public:
    int x, y;
    CPoint_HZ()
    {
    }
    CPoint_HZ(int x1, int y1):x(x1), y(y1){}
};

class Algorithm
{
public:
   
    void FindMin(CPoint_HZ p[], CPoint_HZ p1, CPoint_HZ &pMin);
    void Panduan(CPoint_HZ p[], CPoint_HZ p1);
    void Initial(CPoint_HZ &p1);
};

void Algorithm::Initial(CPoint_HZ &p1)
{
    p1.x = 5;
    p1.y = 6;
}

void Algorithm::FindMin(CPoint_HZ p[], CPoint_HZ p1, CPoint_HZ &pMin)
{
    int i;
    float d, dmin;
    dmin = sqrt(pow((p[0].x - p1.x), 2.0) + pow((p[0].y - p1.y), 2.0));
    pMin = p[0];
    for (i = 1; i < 10; i++)
    {
        d = sqrt(pow((p[i].x - p1.x), 2.0) + pow((p[i].y - p1.y), 2.0));
        if (d < dmin)  
        {
            dmin = d;
            pMin = p[i];
        }
    }
}

void Algorithm::Panduan(CPoint_HZ p[], CPoint_HZ p1)
{
    if((p1.x * p1.x )< p1.y)
    {
        cout<<"no"<<"\n";
    }
    else
    {
        cout<<"yes"<<"\n";
    }
}

int main()
{
    Algorithm a;
    CPoint_HZ p1;
    CPoint_HZ pt[10];
    CPoint_HZ PMin;

    pt[0] = CPoint_HZ(1,1);
   
    a.Initial(p1);                
    a.Panduan(pt, p1);     
    a.FindMin(pt, p1, PMin); 

    cout << "PMin:(" << PMin.x << "," << PMin.y << ")" << "\n";

    return 0;
}
