#include <iostream>
using namespace std;

class Shape {
public:
    virtual double getArea() const = 0;
    virtual double getPerim() const = 0;
    virtual ~Shape() = default;
};

class Rectangle : public Shape {
    double length, width;
public:
    Rectangle(double l, double w) : length(l), width(w) {}
    double getArea() const override { return length * width; }
    double getPerim() const override { return 2 * (length + width); }
};

class Circle : public Shape {
    double radius;
public:
    Circle(double r) : radius(r) {}
    double getArea() const override { return 3.141592653589793 * radius * radius; }
    double getPerim() const override { return 2 * 3.141592653589793 * radius; }
};

int main() {
    Rectangle r(4, 3);
    Circle c(2);
    Shape* shapes[] = {&r, &c};
    for (int i = 0; i < 2; ++i) {
        cout << (i == 0 ? "Rectangle" : "Circle") << endl;
        cout << "Area: " << shapes[i]->getArea() << endl;
        cout << "Perimeter: " << shapes[i]->getPerim() << endl;
    }
    return 0;
}
