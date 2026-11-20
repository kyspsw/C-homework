// 习题 5-13 头文件：类 X、Y、Z 与函数 h 的声明
// 声明顺序很关键：Y::g 必须"先被声明"，才能被 X 声明为自己的友元函数
#ifndef XYZ_H
#define XYZ_H

class X;                    // ① 前置声明：Y、Z 的成员函数参数需要 X*
void h(X* px);              // ② 先声明全局函数 h，供 X 作为友元使用

class Y {
public:
    void g(X* px);          // ③ 先声明 Y::g，随后 X 才能写 friend void Y::g(X*)
};

class X {
    friend void Y::g(X* px);   // 成员函数作友元：只授权 Y 的这一个函数
    friend class Z;            // 友元类：Z 的所有成员函数都被授权
    friend void h(X* px);      // 普通函数作友元
public:
    X(int v = 0);
    int getI() const;          // 只读接口，main 用它验证结果
private:
    int i;                     // 私有成员，外部只能通过友元或公有接口访问
};

class Z {
public:
    void f(X* px);          // 对 X 的 i 加 5
};

#endif
