#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// 统计字母个数
int countLetters(string s) {
    int count = 0;

    for (int i = 0; i < s.length(); i++) {
        if (isalpha(static_cast<unsigned char>(s[i]))) {
            count++;
        }
    }

    return count;
}

int main() {
    string s;

    cout << "请输入一个英文句子：";
    getline(cin, s);

    cout << "字母的个数为：" << countLetters(s) << endl;

    return 0;
}
