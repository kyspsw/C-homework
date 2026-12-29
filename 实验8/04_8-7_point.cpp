#include <iostream>
using namespace std;

class Point {
    int x, y;
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    Point& operator++() {
        ++x; ++y;
        return *this;
    }
    Point operator++(int) {
        Point old = *this;
        ++(*this);
        return old;
    }
    Point& operator--() {
        --x; --y;
        return *this;
    }
    Point operator--(int) {
        Point old = *this;
        --(*this);
        return old;
    }
    void show() const { cout << '(' << x << ", " << y << ')' << endl; }
};

int main() {
    Point p(2, 3);
    cout << "Original: "; p.show();
    cout << "++p: "; (++p).show();
    cout << "p++: "; (p++).show();
    cout << "Now p: "; p.show();
    cout << "--p: "; (--p).show();
    cout << "p--: "; (p--).show();
    cout << "Now p: "; p.show();
    return 0;
}
