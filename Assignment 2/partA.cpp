// Assignment 2 - Part A: Header Encoding

#include <iostream>
#include <cstring>

using namespace std;

const int MAX_HEADER = 300;
const int MAX_LINE = 300;
const int MAX_KEY = 10;

void getKey(int index, char key[])
{
    int length = 1;
    int count = 1;  // 目前長度的密鑰數目

    while (index >= count) {
        index = index - count;
        length = length + 1;
        count = (1 << length) - 1;
    }

    int value = index + 1;

    for (int i = 0; i < length; i++) {
        key[length - 1 - i] = ((value >> i) & 1) ? '1' : '0';
    }
    key[length] = '\0';
}

void removeCarriageReturn(char line[])
{
    int length = strlen(line);
    while (length > 0 && line[length - 1] == '\r') {
        line[length - 1] = '\0';
        length = length - 1;
    }
}

void readHeader(char header[])
{
    cin.getline(header, MAX_HEADER);
    removeCarriageReturn(header);

    if (strncmp(header, "Enter Header:", 13) == 0) {
        char *rest = header + 13;
        while (*rest == ' ') {
            rest = rest + 1;
        }
        if (*rest != '\0') {
            strcpy(header, rest);
        } else {
            cin.getline(header, MAX_HEADER);
            removeCarriageReturn(header);
        }
    }
}

char readCharacter()
{
    char line[MAX_LINE];

    cin.getline(line, MAX_LINE);
    removeCarriageReturn(line);

    if (strncmp(line, "Character?", 10) == 0) {
        char *rest = line + 10;
        if (*rest != '\0') {
            return *rest;
        }
    } else if (line[0] != '\0') {
        return line[0];
    }

    // 字元在下一行。
    line[0] = '\0';
    if (cin.getline(line, MAX_LINE)) {
        removeCarriageReturn(line);
        if (line[0] != '\0') {
            return line[0];
        }
    }

    // 輸入是一個空行。這個字元是空格。
    return ' ';
}

int main()
{
    char header[MAX_HEADER];
    char key[MAX_KEY];
    char target;

    cout << "Enter Header:" << endl;
    readHeader(header);

    cout << "Character?";
    target = readCharacter();

    // 標題可以在多個位置出現相同的字元。
    // 每個位置都有自己的密鑰。
    // 第一個密鑰緊接在 "Character?" 之後。之後的密鑰各自佔一行。
    for (int i = 0; i < (int)strlen(header); i++) {
        if (header[i] == target) {
            getKey(i, key);
            cout << key << endl;
        }
    }

    return 0;
}
