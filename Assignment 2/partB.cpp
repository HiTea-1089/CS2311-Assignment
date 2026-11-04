// Assignment 2 - Part B: Message Decoding
// The program reads a header and an encoded message.
// It decodes the message and prints the decoded message.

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

// offsetOf[L] is the index of the first key with the length L.
// The keys with the length L are the binary values from 1 to 2^L - 1.
int offsetOf[8];

// removeCarriageReturn removes the carriage return at the end of the line.
// The spaces are not removed. The spaces can be part of the header.
void removeCarriageReturn(char line[])
{
    int length = strlen(line);
    while (length > 0 && line[length - 1] == '\r') {
        line[length - 1] = '\0';
        length = length - 1;
    }
}

// readHeader reads the header from the input.
// The function removes the text of the prompt if the prompt is in the input.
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

// readCodeLine reads one line of the encoded message.
// The digits of the line are added to the end of the code.
// The function returns false if there is no more input.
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

        // The lines with no digits have no data. The function reads the next line.
        if (hasDigit) {
            return true;
        }
    }
}

// ensureDigits makes sure that the code has at least the number of digits.
// The function returns false if the code ends before this happens.
bool ensureDigits(int number)
{
    while (codeLength - codePos < number) {
        if (!readCodeLine()) {
            return false;
        }
    }
    return true;
}

// readBits reads the number of bits from the code.
// The function returns false if the code ends before this happens.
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

    // The first key with the length 1 has the index 0.
    // The next keys have the length 2. The next keys have the length 3.
    offsetOf[1] = 0;
    for (int length = 2; length <= 7; length++) {
        offsetOf[length] = offsetOf[length - 1] + (1 << (length - 1)) - 1;
    }

    cout << "Enter code:" << endl;
    readCodeLine();

    // The message has many segments.
    // Each segment starts with the 3 digits of the length of the keys.
    // The segment ends with the zeros of the same length.
    // The message ends with the digits "000".
    while (true) {
        int keyLength = 0;
        if (!readBits(3, keyLength)) {
            break;
        }

        // The digits "000" end the message.
        if (keyLength == 0) {
            break;
        }

        // The keys have a maximum length of 7.
        if (keyLength > 7) {
            break;
        }

        while (true) {
            int value = 0;
            if (!readBits(keyLength, value)) {
                break;
            }

            // The zeros of the key length end the segment.
            if (value == 0) {
                break;
            }

            int index = offsetOf[keyLength] + value - 1;
            cout << header[index];
        }
    }

    cout << endl;

    return 0;
}
