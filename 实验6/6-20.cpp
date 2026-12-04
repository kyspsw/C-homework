#include <iostream>
using namespace std;

class SimpleCircle {
private:
    int *itsRadius;

public:
    // 默认构造函数
    SimpleCircle() {
        itsRadius = new int(5);
    }

    // 带参数的构造函数
    SimpleCircle(int r) {
        itsRadius = new int(r);
    }

    // 拷贝构造函数：深拷贝
    SimpleCircle(const SimpleCircle &other) {
        itsRadius = new int(*other.itsRadius);
    }

    // 赋值运算符：深拷贝
    SimpleCircle& operator=(const SimpleCircle &other) {
        if (this != &other) {
            *itsRadius = *other.itsRadius;
        }
        return *this;
    }

    // 析构函数
    ~SimpleCircle() {
        delete itsRadius;
        itsRadius = 0;
    }

    // 设置半径
    void SetRadius(int r) {
        *itsRadius = r;
    }

    // 获取半径
    int GetRadius() const {
        return *itsRadius;
    }

    // 计算面积
    double GetArea() const {
        return 3.14159 * (*itsRadius) * (*itsRadius);
    }
};

int main() {
    SimpleCircle c1;

    cout << "c1 radius: " << c1.GetRadius() << endl;

    c1.SetRadius(10);

    cout << "c1 new radius: " << c1.GetRadius() << endl;
    cout << "c1 area: " << c1.GetArea() << endl;

    SimpleCircle c2(20);

    cout << "c2 radius: " << c2.GetRadius() << endl;

    // 测试深拷贝
    SimpleCircle c3 = c2;
    c3.SetRadius(30);

    cout << "c2 radius: " << c2.GetRadius() << endl;
    cout << "c3 radius: " << c3.GetRadius() << endl;

    return 0;
}
