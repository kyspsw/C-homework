#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

class Function {
public:
    virtual double operator()(double x) const = 0;
    virtual ~Function() = default;
};

class MyFunction : public Function {
public:
    double operator()(double x) const override {
        return log(1 + x) / (1 + x * x);
    }
};

class Integration {
public:
    virtual double operator()(double a, double b, double eps) const = 0;
    virtual ~Integration() = default;
};

class Trapz : public Integration {
    const Function& f;
public:
    Trapz(const Function& f) : f(f) {}
    double operator()(double a, double b, double eps) const override {
        int n = 1;
        double h = b - a;
        double tn = h * (f(a) + f(b)) / 2;
        while (true) {
            double sum = 0;
            for (int k = 0; k < n; ++k)
                sum += f(a + (k + 0.5) * h);
            double t2n = (tn + h * sum) / 2;
            if (fabs(t2n - tn) < eps)
                return t2n;
            tn = t2n;
            n *= 2;
            h /= 2;
        }
    }
};

int main() {
    MyFunction f;
    Trapz trapz(f);
    cout << "TRAPZ Int: " << setprecision(7)
         << trapz(0, 2, 1e-7) << endl;
    return 0;
}
