#include<iostream>
using namespace std;
class CStudent_HZ
{
public:
    float x, y;
    float Vx, Vy;
    float xMax, yMax;
    float t;
    float xLd;
    float nGJ[10000][2];
    int nGj;

    CStudent_HZ()
    {
        x = 1;
        y = 1.8;
        Vx = 10;
        Vy = 5;
        t = 0;
        xLd = 0;
        nGj = 0;
        xMax = 0;
        yMax = 0;
    }
    void Move()
    {
        float g = 9.8;
        float delT = 0.01;
        while (1)
        {
            nGJ[nGj][0] = x;
            nGJ[nGj][1] = y;
            nGj++;

            Vy = Vy - g * delT;
            x += Vx * delT;
            y += Vy * delT;

            if (y <= 0)
            {
                nGJ[nGj][0] = x;
                nGJ[nGj][1] = y;
                nGj++;
                break;
            }
        }
    }
    void ZuiGaoDian()
    {
        if(nGj <= 0) return;
        yMax = nGJ[0][1];
        xMax = nGJ[0][0];
        for (int i = 1; i < nGj; i++)
        {
            if (nGJ[i][1] > yMax)
            {
                yMax = nGJ[i][1];
                xMax = nGJ[i][0];
            }
        }
    }
    void FlyTime()
    {
        if(nGj <= 0) return;
        float delT = 0.01;
        t = delT * (nGj - 1);
    }
    void Luodian()
    {
        if(nGj <= 0) return;
        xLd = nGJ[nGj - 1][0];
    }
    void Output()
    {
        cout << "xMax:" << xMax << '\n';
        cout << "yMax:" << yMax << '\n';
        cout << "t:" << t << '\n';
        cout << "nGj:" << nGj << '\n';
        cout << "xLd:" << xLd << '\n';
    }
};
int main()
{
    CStudent_HZ ball;
    ball.Move();        // 第一步：生成轨迹点
    ball.ZuiGaoDian();  // 第二步：找最高点
    ball.FlyTime();     // 第三步：计算总时间
    ball.Luodian();     // 第四步：获取落地点
    ball.Output();
    return 0;
}
