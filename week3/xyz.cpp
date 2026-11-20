// 习题 5-13 类实现：成员函数与友元函数的定义
// 这些函数都要访问 X 的私有成员 i，因此必须放在 X 的完整定义之后（即 include 头文件之后）
#include "xyz.h"

X::X(int v) : i(v) {}

int X::getI() const {
    return i;
}

// Y 的成员函数 g 凭借"X 的友元"身份，直接访问 X::i
void Y::g(X* px) {
    px->i += 1;
}

// Z 是 X 的友元类，Z 的所有成员函数都能访问 X::i
void Z::f(X* px) {
    px->i += 5;
}

// 全局函数 h 凭借"X 的友元"身份访问 X::i
void h(X* px) {
    px->i += 10;
}
