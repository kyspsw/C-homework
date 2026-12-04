#include <iostream>
#include <string>
using namespace std;

// 递归函数
void reverse(string &s, int left, int right) {
    // 递归终止条件
    if (left >= right) {
        return;
    }

    // 交换首尾字符
    char temp = s[left];
    s[left] = s[right];
    s[right] = temp;

    // 递归处理剩余部分
    reverse(s, left + 1, right - 1);
}

// 题目要求的函数
void reverse(string &s) {
    reverse(s, 0, static_cast<int>(s.size()) - 1);
}

int main() {
    string s;

    cout << "请输入字符串：";
    cin >> s;

    reverse(s);

    cout << "倒序后的字符串：" << s << endl;

    return 0;
}
