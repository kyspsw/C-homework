// 练习3 修正版类实现
#include <iostream>
#include "ctype.h"
using namespace std;

int Ctype::s = 0;      // 静态数据成员类外定义并初始化

Ctype::Ctype() {
    a = 0;
    s++;               // 静态成员 s 在构造函数里被"每个对象"累加，因此是共享计数
    cout << "a=" << ++a << endl;
}

void Ctype::Print() {  // 注意：类外定义时不能再写 static
    cout << "a=" << ++a << endl;   // 普通成员 a：只有拥有 this 指针的普通成员函数才能访问
    cout << "s=" << ++s << endl;
}
