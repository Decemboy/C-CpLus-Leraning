#include<iostream>
using namespace std;

class Wuziqi_HZ
{
public:
    int QP[19][19];
    int color;
    int hang, lie;
    int IfEnd;
    void InitialQP();
    void Output();
    void ChangeColor();
    void Judge();
    void XiaQi();
};
int main() 
{
    Wuziqi_HZ wzq; 
    wzq.InitialQP();
    while (1) 
    {
        wzq.XiaQi();
        wzq.Output();
        wzq.Judge();
        if(wzq.IfEnd == 1)
        {
            break;
        }
        wzq.ChangeColor();
    }

}

void Wuziqi_HZ::InitialQP()
{
    for (int i = 0; i < 19; i++)
    {
        for (int j = 0; j < 19; j++)
        {
            QP[i][j] = 0;
        }
    }
    color = 1;
    IfEnd = 0;
}

void Wuziqi_HZ::XiaQi()
{
  cout << "qing xuanshou " << color << " xiaqi\n";
  cin >> hang >> lie;
  QP[hang][lie] = color;
}

void Wuziqi_HZ::ChangeColor()
{
    if (color == 1)
        color = 2;
    else
        color = 1;
}

void Wuziqi_HZ::Output()
{
    for (int i = 0; i < 19; i++)
    {
        for (int j = 0; j < 19; j++)
        {
            if(QP[i][j] == 0)
                cout <<0<< " ";
            else if (QP[i][j] == 1)
                cout << "* ";
            else
                cout << "# ";
        }
        cout<<"\n";
    }
}

void Wuziqi_HZ::Judge()
{
    int i,j;
    int left=0, right=0;
    for (i = lie; i >=0; i--)
    {
        for (j = lie; j <=19;j++)
        {
            if (QP[hang][i] == color)
            {
                left++;
            }
            else if(QP[hang][j] == color)
            {
                right++;
            }
        }
        if (left + right == 4)
        {
            cout << "xuanshou" << color << "win\n";
            IfEnd = 1;
        }
    }
}
   
    
