#include<iostream>
using namespace std;

class CCircle
{
public:
    int x, y, r;
    CCircle():x(10),y(10),r(8)
    {

    }
};

class Point{
public:
    int x, y;
};

class CRectangle
{
public:
    Point p1, p2, p3, p4;
    CRectangle() 
    { 
        p1.x = 8, p1.y = 8;
        p2.x = 8, p2.y = 6;   
        p3.x = 12, p3.y = 6;
        p4.x = 12, p4.y = 8;  
    }
};

class Robot
{
public:  
  CCircle cir;
  CRectangle ret;
  void Move(char key)
  {
    if(key=='w'){
      cir.y += 1;
      ret.p1.y += 1;
      ret.p2.y += 1;
      ret.p3.y += 1;
      ret.p4.y += 1;
    }
    else if(key=='s'){
      cir.y -= 1;
      ret.p1.y -= 1;
      ret.p2.y -= 1;
      ret.p3.y -= 1;
      ret.p4.y -= 1;
    }
    else if(key=='a'){
      cir.x -= 1;
      ret.p1.x -= 1;
      ret.p2.x -= 1;
      ret.p3.x -= 1;
      ret.p4.x -= 1;
    }
    else if(key=='d'){
      cir.x += 1;
      ret.p1.x += 1;
      ret.p2.x += 1;
      ret.p3.x += 1;
      ret.p4.x += 1;
    }
  }

  void getMove(){
    char input;
    while(1){
        cin >> input;
        if(input=='q'){
          break;
        }  
        else if(input=='w'){
          Move(input);
          cout << "cir.y = " << cir.y << "\n";
          cout << "p1.y = " << ret.p1.y << "\n";
          cout << "p2.y = " << ret.p2.y << "\n";
          cout << "p3.y = " << ret.p3.y << "\n";
          cout << "p4.y = " << ret.p4.y << "\n";
        }
        else if(input=='s'){
          Move(input);
          cout << "cir.y = " << cir.y << "\n";
          cout << "p1.y = " << ret.p1.y << "\n";
          cout << "p2.y = " << ret.p2.y << "\n";
          cout << "p3.y = " << ret.p3.y << "\n";
          cout << "p4.y = " << ret.p4.y << "\n";
        }
        else if(input=='a'){
            Move(input);
            cout << "cir.x = " << cir.x << "\n";
            cout << "p1.x = " << ret.p1.x << "\n";
            cout << "p2.x = " << ret.p2.x<< "\n";
            cout << "p3.x = " << ret.p3.x << "\n";
            cout << "p4.x = " << ret.p4.x << "\n";
        }
        else if(input=='d'){
            Move(input);
            cout << "cir.x = " << cir.x<< "\n";
            cout << "p1.x = " << ret.p1.x << "\n";
            cout << "p2.x = " << ret.p2.x << "\n";
            cout << "p3.x = " << ret.p3.x << "\n";
            cout << "p4.x = " << ret.p4.x << "\n";
        }
    }
  }

  void output() { 
    cout << "cir: " << cir.x << "," << cir.y << "\n";
    cout << "p1: " << ret.p1.x << "," << ret.p1.y << "\n";
    cout << "p2: " << ret.p2.x << "," << ret.p2.y << "\n";
    cout << "p3: " << ret.p3.x << "," << ret.p3.y << "\n";
    cout << "p4: " << ret.p4.x << "," << ret.p4.y << "\n";
 }
};

int main() { 
    Robot rob;
    rob.output();
    rob.getMove();
    
}
