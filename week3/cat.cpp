// 习题 5-7 类实现：Cat 的成员函数与静态数据成员定义
#include <iostream>
#include "cat.h"
using namespace std;

// 静态数据成员类外定义并初始化，前面不能加 static
int Cat::numOfCats = 0;

Cat::Cat(const string& n) : name(n) {
    ++numOfCats;
    cout << "构造 Cat（" << name << "），当前 Cat 个体数 = " << numOfCats << endl;
}

Cat::Cat(const Cat& other) : name(other.name) {
    ++numOfCats;                        // 拷贝也是"多了一只猫"
    cout << "拷贝构造 Cat（" << name << "），当前 Cat 个体数 = " << numOfCats << endl;
}

Cat::~Cat() {
    cout << "析构 Cat（" << name << "），当前 Cat 个体数 = " << numOfCats - 1 << endl;
    --numOfCats;
}

int Cat::getNumOfCats() {
    return numOfCats;
}

string Cat::getName() const {
    return name;
}
