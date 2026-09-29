// Assignment 1 - Part A: Lucky Number from Birth Date

#include <iostream>
#include "today.h"
using namespace std;

int main() {
    int y, m, d;
    cout << "Please enter your birth date (yyyy mm dd) : ";
    cin >> y >> m >> d;

    // 年份
    if (y < 1900) {
        cout << "Year not in range!!" << endl;
        return 0;
    }

    // 月份
    if (m < 1 || m > 12) {
        cout << "Invalid date!!" << endl;
        return 0;
    }

    // 判斷閏年
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);

    // 每月最大天數
    int maxDay;
    if (m == 2) {
        maxDay = leap ? 29 : 28;
    } else if (m == 4 || m == 6 || m == 9 || m == 11) {
        maxDay = 30;
    } else {
        maxDay = 31;
    }

    if (d < 1 || d > maxDay) {
        cout << "Invalid date!!" << endl;
        return 0;
    }

    // 今天日期
    int cy = ThisYear();
    int cm = ThisMonth();
    int cd = ThisDay();

    // 未来日期
    if (y > cy || (y == cy && m > cm) || (y == cy && m == cm && d > cd)) {
        cout << "You are not born yet!!" << endl;
        return 0;
    }

    // 輸出生日
    if (y == cy && m == cm && d == cd) {
        cout << "Happy Birthday!!" << endl;
    } else {
        cout << "Your birthday was on " << d;

        // 後綴
        if (d >= 11 && d <= 13) {
            cout << "th";
        } else if (d % 10 == 1) {
            cout << "st";
        } else if (d % 10 == 2) {
            cout << "nd";
        } else if (d % 10 == 3) {
            cout << "rd";
        } else {
            cout << "th";
        }

        // 月份英文名
        cout << " ";
        if (m == 1) cout << "January";
        else if (m == 2) cout << "February";
        else if (m == 3) cout << "March";
        else if (m == 4) cout << "April";
        else if (m == 5) cout << "May";
        else if (m == 6) cout << "June";
        else if (m == 7) cout << "July";
        else if (m == 8) cout << "August";
        else if (m == 9) cout << "September";
        else if (m == 10) cout << "October";
        else if (m == 11) cout << "November";
        else cout << "December";

        cout << " " << y << "." << endl;
    }

    // 計算 Lucky Number
    int sum = 0;
    int t = y;
    while (t > 0) { sum += t % 10; t /= 10; }
    t = m;
    while (t > 0) { sum += t % 10; t /= 10; }
    t = d;
    while (t > 0) { sum += t % 10; t /= 10; }

    while (sum >= 10) {
        int s2 = 0;
        while (sum > 0) { s2 += sum % 10; sum /= 10; }
        sum = s2;
    }

    cout << "Your lucky number is " << sum << "." << endl;

    return 0;
}