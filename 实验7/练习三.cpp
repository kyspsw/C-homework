
#include <iostream>
using namespace std;

class Base
{
public:
    Base(int i)
    {
        a = i;
    }

protected:
    int a;
};

class Derived : public Base
{
public:
    Derived() : Base(0)
    {
        b = 0;
    }

    Derived(int i) : Base(i)
    {
        b = i;
    }

    void Print()
    {
        cout << "a=" << a << ",b=" << b << endl;
    }

private:
    int b;
};

int main()
{
    Derived d1;
    Derived d2(12);

    d1.Print();
    d2.Print();

    return 0;
}

