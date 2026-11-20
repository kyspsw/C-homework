// 练习2 头文件：Student 类声明
#ifndef STUDENT_H
#define STUDENT_H

class Student {
public:
    Student();                 // 构造函数：登记学号、学生总数加 1
    void Print() const;        // 输出学号和学生总数
private:
    static int count;          // 静态数据成员：所有学生共享的学生总数
    int StudentNo;             // 普通数据成员：每个学生自己的学号
};

#endif
