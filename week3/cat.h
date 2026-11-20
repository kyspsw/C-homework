// 习题 5-7 头文件：Cat 类声明
#ifndef CAT_H
#define CAT_H
#include <string>

class Cat {
public:
    Cat(const std::string& n = "anonymous");
    Cat(const Cat& other);
    ~Cat();
    static int getNumOfCats();          // 静态成员函数：读取共享的个体数
    std::string getName() const;
private:
    std::string name;
    static int numOfCats;               // 静态数据成员：所有 Cat 共享的个体数
};

#endif
