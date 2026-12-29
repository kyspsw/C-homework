#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>
using namespace std;

class Date {
    int year, month, day, totalDays;
public:
    Date(int y, int m, int d) : year(y), month(m), day(d) {
        if (y < 1 || m < 1 || m > 12 || d < 1 || d > getMaxDay())
            throw invalid_argument("Invalid date");
        int p = y - 1;
        totalDays = p * 365 + p / 4 - p / 100 + p / 400 + d;
        for (int i = 1; i < m; ++i) {
            static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
            totalDays += days[i-1] + (i == 2 && isLeapYear());
        }
    }
    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    bool isLeapYear() const {
        return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    }
    int getMaxDay() const {
        static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        return days[month-1] + (month == 2 && isLeapYear());
    }
    int operator-(const Date& d) const { return totalDays - d.totalDays; }
    void show() const { cout << year << '-' << month << '-' << day; }
};

class Accumulator {
    Date lastDate;
    double value, sum;
public:
    Accumulator(const Date& d, double v) : lastDate(d), value(v), sum(0) {}
    double getSum(const Date& d) const {
        return sum + value * (d - lastDate);
    }
    void change(const Date& d, double v) {
        sum = getSum(d);
        lastDate = d;
        value = v;
    }
    void reset(const Date& d, double v) {
        lastDate = d;
        value = v;
        sum = 0;
    }
};

class Account {
    string id;
    double balance;
    static double total;
protected:
    Account(const Date& d, const string& id) : id(id), balance(0) {
        d.show();
        cout << "\t#" << id << " created\n";
    }
    void record(const Date& d, double amount, const string& desc) {
        amount = round(amount * 100) / 100;
        balance += amount;
        total += amount;
        d.show();
        cout << "\t#" << id << "\t" << amount << "\t"
             << balance << "\t" << desc << endl;
    }
    void error(const string& msg) const { cout << "Error: " << msg << endl; }
public:
    virtual ~Account() = default;
    const string& getId() const { return id; }
    double getBalance() const { return balance; }
    static double getTotal() { return total; }
    virtual void deposit(const Date&, double, const string&) = 0;
    virtual void withdraw(const Date&, double, const string&) = 0;
    virtual void settle(const Date&) = 0;
    virtual void show() const {
        cout << id << " Balance: " << balance;
    }
};

double Account::total = 0;

class SavingsAccount : public Account {
    Accumulator acc;
    double rate;
public:
    SavingsAccount(const Date& d, const string& id, double r)
        : Account(d, id), acc(d, 0), rate(r) {}
    void deposit(const Date& d, double a, const string& s) override {
        if (a <= 0) { error("Invalid amount"); return; }
        record(d, a, s);
        acc.change(d, getBalance());
    }
    void withdraw(const Date& d, double a, const string& s) override {
        if (a <= 0 || a > getBalance()) { error("Invalid amount or insufficient balance"); return; }
        record(d, -a, s);
        acc.change(d, getBalance());
    }
    void settle(const Date& d) override {
        if (d.getMonth() == 1) {
            double interest = acc.getSum(d) * rate /
                (d - Date(d.getYear() - 1, 1, 1));
            if (interest != 0) record(d, interest, "interest");
            acc.reset(d, getBalance());
        }
    }
};

class CreditAccount : public Account {
    Accumulator acc;
    double credit, rate, fee;
    double getDebt() const { return getBalance() < 0 ? getBalance() : 0; }
public:
    CreditAccount(const Date& d, const string& id, double c, double r, double f)
        : Account(d, id), acc(d, 0), credit(c), rate(r), fee(f) {}
    double getAvailableCredit() const { return credit + getDebt(); }
    void deposit(const Date& d, double a, const string& s) override {
        if (a <= 0) { error("Invalid amount"); return; }
        record(d, a, s);
        acc.change(d, getDebt());
    }
    void withdraw(const Date& d, double a, const string& s) override {
        if (a <= 0 || a > getBalance() + credit) { error("Invalid amount or credit exceeded"); return; }
        record(d, -a, s);
        acc.change(d, getDebt());
    }
    void settle(const Date& d) override {
        double interest = acc.getSum(d) * rate;
        if (interest != 0) record(d, interest, "interest");
        if (d.getMonth() == 1) record(d, -fee, "annual fee");
        acc.reset(d, getDebt());
    }
    void show() const override {
        Account::show();
        cout << " Available credit: " << getAvailableCredit();
    }
};

int main() {
    Date date(2008, 11, 1);
    SavingsAccount sa1(date, "S3755217", 0.015);
    SavingsAccount sa2(date, "02342342", 0.015);
    CreditAccount ca(date, "C5392394", 10000, 0.0005, 50);
    Account* accounts[] = {&sa1, &sa2, &ca};
    const int n = sizeof(accounts) / sizeof(accounts[0]);
    cout << "(d)deposit (w)withdraw (s)show (c)change day (n)next month (e)exit\n";
    char cmd;
    while (true) {
        date.show();
        cout << "\tTotal: " << Account::getTotal() << "\tcommand> ";
        if (!(cin >> cmd) || cmd == 'e') break;
        switch (cmd) {
        case 'd': case 'w': {
            int index;
            double amount;
            string desc;
            if (!(cin >> index >> amount)) return 0;
            getline(cin, desc);
            if (index < 0 || index >= n) {
                cout << "Invalid account\n";
                break;
            }
            if (cmd == 'd') accounts[index]->deposit(date, amount, desc);
            else accounts[index]->withdraw(date, amount, desc);
            break;
        }
        case 's':
            for (int i = 0; i < n; ++i) {
                cout << '[' << i << "] ";
                accounts[i]->show();
                cout << endl;
            }
            break;
        case 'c': {
            int day;
            if (!(cin >> day)) return 0;
            if (day < date.getDay() || day > date.getMaxDay())
                cout << "Invalid day\n";
            else date = Date(date.getYear(), date.getMonth(), day);
            break;
        }
        case 'n':
            if (date.getMonth() == 12) date = Date(date.getYear() + 1, 1, 1);
            else date = Date(date.getYear(), date.getMonth() + 1, 1);
            for (int i = 0; i < n; ++i) accounts[i]->settle(date);
            break;
        default:
            cout << "Unknown command\n";
        }
    }
    return 0;
}
