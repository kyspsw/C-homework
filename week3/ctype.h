// 练习3 修正版头文件：Ctype 类声明
// 相对原始错误代码的修改：① 删掉类定义末尾多余的 "};"；② Print 改为普通成员函数
#ifndef CTYPE3_H
#define CTYPE3_H

class Ctype {
public:
    Ctype();
    void Print();          // 原为 static，无法访问非静态成员 a，改为普通成员函数
private:
    int a;
    static int s;
};

#endif
