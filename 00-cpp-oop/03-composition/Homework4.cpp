#include <iostream>
#include <string>
#include <fstream> // 输出到文件需要用到这个头文件

using namespace std;

// 1. 定义一个部件类
class Part {
public:
    string brand;   // 牌子
    string model;   // 型号
    double price;   // 价格

    // 默认构造函数
    Part() {
        brand = "未知";
        model = "未知";
        price = 0.0;
    }

    // 带参数的构造函数，用于初始化
    Part(string b, string m, double p) {
        brand = b;
        model = m;
        price = p;
    }

    // 键盘输入部件属性
    void input() {
        cout << "请输入牌子: ";
        cin >> brand;
        cout << "请输入型号: ";
        cin >> model;
        cout << "请输入价格: ";
        cin >> price;
    }
};

// 2. 定义电脑类
class Computer {
public:
    // 电脑的5个部件
    Part cpu;
    Part memory;
    Part monitor;
    Part chassis;   // 机箱
    Part hardDisk;  // 硬盘

    // 构造函数：初始化这5个部件
    Computer() {
        cpu = Part("Intel", "i7", 2000.0);
        memory = Part("Kingston", "16G", 400.0);
        monitor = Part("Dell", "24寸", 1000.0);
        chassis = Part("NZXT", "H510", 500.0);
        hardDisk = Part("Samsung", "1TB", 800.0);
    }

    // 析构函数（刚开始学，写一个简单的即可）
    ~Computer() {
        // 这里什么都不做也可以，或者打印一句提示
        // cout << "电脑对象被销毁了" << endl; 
    }

    // 键盘输入所有部件属性
    void inputAll() {
        cout << "--- 请输入CPU信息 ---" << endl;
        cpu.input();
        cout << "--- 请输入内存信息 ---" << endl;
        memory.input();
        cout << "--- 请输入显示器信息 ---" << endl;
        monitor.input();
        cout << "--- 请输入机箱信息 ---" << endl;
        chassis.input();
        cout << "--- 请输入硬盘信息 ---" << endl;
        hardDisk.input();
    }

    // 输出所有属性到文件
    void saveToFile() {
        // 打开一个名为 "Computer.txt" 的文件
        ofstream outFile("Computer.txt");
        
        // 写入文件（就像用 cout 一样，只是换成了 outFile）
        outFile << "--- 电脑配置清单 ---" << endl;
        outFile << "CPU: " << cpu.brand << " " << cpu.model << " " << cpu.price << "元" << endl;
        outFile << "内存: " << memory.brand << " " << memory.model << " " << memory.price << "元" << endl;
        outFile << "显示器: " << monitor.brand << " " << monitor.model << " " << monitor.price << "元" << endl;
        outFile << "机箱: " << chassis.brand << " " << chassis.model << " " << chassis.price << "元" << endl;
        outFile << "硬盘: " << hardDisk.brand << " " << hardDisk.model << " " << hardDisk.price << "元" << endl;

        // 关闭文件
        outFile.close();
        cout << "数据已成功保存到 Computer.txt 文件！" << endl;
    }
};

int main() {
    Computer myPC;

    myPC.saveToFile();

    return 0;
}