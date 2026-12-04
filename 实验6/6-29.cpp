#include <iostream>
using namespace std;

int main() {
    int arr[] = {1, 2, 3};

    int *p = &arr[0];

    *p = 5;

    cout << "arr[0] = " << arr[0] << endl;
    cout << "arr[1] = " << arr[1] << endl;
    cout << "arr[2] = " << arr[2] << endl;

    return 0;
}
