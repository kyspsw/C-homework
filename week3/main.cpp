// 习题 5-13 测试主函数（与 xyz.h、xyz.cpp 分开存放在不同文件中）
#include <iostream>
#include "xyz.h"
using namespace std;

int main() {
    X x(100);
    cout << "初始值           X::i = " << x.getI() << endl;

    Y y;
    y.g(&x);                  // 友元函数（另一类的成员函数）：+1
    cout << "y.g(&x) 之后     X::i = " << x.getI() << "   (+1)" << endl;

    Z z;
    z.f(&x);                  // 友元类 Z 的成员函数：+5
    cout << "z.f(&x) 之后     X::i = " << x.getI() << "   (+5)" << endl;

    h(&x);                    // 全局友元函数：+10
    cout << "h(&x)   之后     X::i = " << x.getI() << "   (+10)" << endl;

    // main 不是 X 的友元，只能通过公有接口 getI() 读；若写 x.i 将编译报错
    return 0;
}
