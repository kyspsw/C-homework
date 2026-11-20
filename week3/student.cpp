// 练习2 类实现：Student 类的成员函数与静态数据成员定义
#include <iostream>
#include "student.h"
using namespace std;

// 静态数据成员必须在类外初始化，前面不能加 static
int Student::count = 0;

Student::Student() {
    ++count;               // 共享的总数加 1
    StudentNo = count;     // 本人的学号取当前总数
}

void Student::Print() const {
    cout << "Student" << StudentNo << " ";
    cout << "count=" << count << endl;
}
