// Assignment 1 - Part B: Birthday Gift

#include <iostream>
using namespace std;

int main() {
    int a, b, c, d, n;
    cin >> a >> b >> c >> d >> n;

    int count = 0;
    // 枚舉所有可能
    for (int i = 0; i <= a; i++) {          // $1 數量
        for (int j = 0; j <= b; j++) {      // $3 數量
            for (int k = 0; k <= c; k++) {  // $5 數量
                for (int l = 0; l <= d; l++) { // $10 數量
                    int total = i * 1 + j * 3 + k * 5 + l * 10;
                    if (total == n) {
                        count++;
                    }
                }
            }
        }
    }

    if (count > 0) {
        cout << count << endl;
    } else {
        cout << "no" << endl;
    }

    return 0;
}