// Assignment 2 - Part A: Header Encoding
// The program reads a header and one character.
// It prints the key of every occurrence of the character in the header.

#include <iostream>
#include <cstring>

using namespace std;

const int MAX_HEADER = 300;
const int MAX_LINE = 300;
const int MAX_KEY = 10;

// getKey writes the key of the character at the index in the header.
// The first key has one digit. The next three keys have two digits.
// The next seven keys have three digits. The order continues.
// The keys of the same length are in the order of the binary value.
// The key with only '0's does not exist.
void getKey(int index, char key[])
{
    int length = 1;
    int count = 1;  // The number of keys with the current length.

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

// readCharacter reads the character from the input.
// The function removes the text of the prompt if the prompt is in the input.
// The function returns the space if the input has an empty line.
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

    // The character is on the next line.
    line[0] = '\0';
    if (cin.getline(line, MAX_LINE)) {
        removeCarriageReturn(line);
        if (line[0] != '\0') {
            return line[0];
        }
    }

    // The input has an empty line. The character is the space.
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
    cout << endl;

    // The header can have the same character at more than one place.
    // Each place has its own key.
    for (int i = 0; i < (int)strlen(header); i++) {
        if (header[i] == target) {
            getKey(i, key);
            cout << key << endl;
        }
    }

    return 0;
}
