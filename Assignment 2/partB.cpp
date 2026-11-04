// Assignment 2 - Part B: Message Decoding

#include <iostream>
#include <cstring>

using namespace std;

const int MAX_HEADER = 300;
const int MAX_LINE = 8000;
const int MAX_CODE = 200000;

char header[MAX_HEADER];
char code[MAX_CODE];

int codeLength = 0;
int codePos = 0;

// 長度為 L 的密鑰，其二進位值由 1 到 2^L - 1。
int offsetOf[8];

void removeCarriageReturn(char line[])
{
    int length = strlen(line);
    while (length > 0 && line[length - 1] == '\r') {
        line[length - 1] = '\0';
        length = length - 1;
    }
}

void readHeader()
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

bool readCodeLine()
{
    char line[MAX_LINE];

    while (true) {
        if (!cin.getline(line, MAX_LINE)) {
            return false;
        }

        removeCarriageReturn(line);

        bool hasDigit = false;
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == '0' || line[i] == '1') {
                if (codeLength < MAX_CODE - 1) {
                    code[codeLength] = line[i];
                    codeLength = codeLength + 1;
                }
                hasDigit = true;
            }
        }

        // 沒有數字的行不含資料。函式會讀取下一行。
        if (hasDigit) {
            return true;
        }
    }
}

bool ensureDigits(int number)
{
    while (codeLength - codePos < number) {
        if (!readCodeLine()) {
            return false;
        }
    }
    return true;
}

bool readBits(int number, int &value)
{
    if (!ensureDigits(number)) {
        return false;
    }

    value = 0;
    for (int i = 0; i < number; i++) {
        value = value * 2 + ((code[codePos] == '1') ? 1 : 0);
        codePos = codePos + 1;
    }
    return true;
}

int main()
{
    cout << "Enter Header:" << endl;
    readHeader();

    offsetOf[1] = 0;
    for (int length = 2; length <= 7; length++) {
        offsetOf[length] = offsetOf[length - 1] + (1 << (length - 1)) - 1;
    }

    // 提示文字之後要換行。解碼出來的訊息在下一行。
    cout << "Enter code:" << endl;
    readCodeLine();

    while (true) {
        int keyLength = 0;
        if (!readBits(3, keyLength)) {
            break;
        }

        // 數字 "000" 結束訊息。
        if (keyLength == 0) {
            break;
        }

        // 密鑰的最大長度是 7。
        if (keyLength > 7) {
            break;
        }

        while (true) {
            int value = 0;
            if (!readBits(keyLength, value)) {
                break;
            }

            // 與密鑰長度相同的 '0' 結束這個區段。
            if (value == 0) {
                break;
            }

            int index = offsetOf[keyLength] + value - 1;
            cout << header[index];
        }
    }

    return 0;
}