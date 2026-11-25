#include <iostream>
using namespace std;
class Time
{
public:
    int h, m, s;
    Time(int h1, int m1, int s1) : h(h1), m(m1), s(s1) 
    {
    }
    Time()
    {
        h = 0;
        m = 0;
        s = 0;
    }
    void input(char c)
    {
        while(1)
        {
          cin >> c;
          if(c=='g')
          {
              s++;
              if(s>=60)
              {
                  s=0;
                  m++;
                  if(m>=60)
                  {
                      m=0;
                      h++;
                      if(h>=24)
                      {
                          h=0;
                      }
                  }
              }
          }
          else
          {
            if(c=='q')
              break;
          }
          show();
        }
    }
    
    void show()
    {
        cout<<h<<":"<<m<<":"<<s<<"\n";
    }
};
int main() 
{
  Time t;
  char c;
  t.input(c);
  t.show();
  return 0;
}