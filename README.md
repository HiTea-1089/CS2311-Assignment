# CS2311 Assignments

This repository contains my work for the CS2311 course. Each assignment is in its own folder.

## Folders

- `Assignment 1/` — contains two C++ programs. The programs are Part A and Part B.
- `Assignment 2/` — contains two C++ programs. The programs are Part A and Part B.

More assignments will be added here later.

## Tools

All programs are written in C++. The programs use only `<iostream>` and `<cstring>`. The programs can be compiled with any standard C++ compiler such as `g++`.

---

## Assignment 1

### Files

- `partA.cpp` — Lucky Number from Birth Date
- `partB.cpp` — Birthday Gift (coin combinations)
- `today.h` — Helper header that returns the current year, month, and day
- `partA.exe`, `partB.exe` — Pre-built Windows executables

### How to Compile

```bash
g++ partA.cpp -o partA
g++ partB.cpp -o partB
```

To run:

```bash
./partA
./partB
```

### Part A — Lucky Number

The program asks for your birth date as `yyyy mm dd`.

The program does the following.

1. The program checks that the year is at least 1900.
2. The program checks that the month is between 1 and 12.
3. The program checks that the day is valid. The program takes leap years into account.
4. The program checks that the date is not in the future. If the date is today, the program prints `Happy Birthday!!`. Otherwise, the program prints your birthday in a friendly English format, for example `Your birthday was on 5th May 2003.`
5. The program computes your lucky number. The program adds up all the digits of the date. Then, the program repeats the process until only one digit is left.

Example input:

```
1990 1 1
```

Example output:

```
Your birthday was on 1st January 1990.
Your lucky number is 2.
```

### Part B — Birthday Gift

The program reads five integers: `a b c d n`.

- `a` — number of $1 coins available
- `b` — number of $3 coins available
- `c` — number of $5 coins available
- `d` — number of $10 coins available
- `n` — the target amount of money

The program counts how many different combinations of these coins add up exactly to `n`.

If at least one combination exists, the program prints the count. If no combination exists, the program prints `no`.

Example input:

```
2 1 1 1 12
```

Example output:

```
2
```

---

## Assignment 2 — Message Encoding and Decoding Scheme

The assignment has two parts. The program uses a binary key for each character of a header. The program encodes a header in Part A. The program decodes a message in Part B.

### Files

- `partA.cpp` — Part 1 Header Encoding
- `partB.cpp` — Part 2 Message Decoding
- `partA.exe`, `partB.exe` — Pre-built Windows executables

### How to Compile

```bash
g++ partA.cpp -o partA
g++ partB.cpp -o partB
```

To run:

```bash
./partA
./partB
```

### The Encoding Scheme

The header is a line of printable characters. The header has a maximum of 247 characters. The printable characters are the ASCII characters from 32 to 126. The space is a printable character.

Each character of the header has one key. The key is a binary string of `0`s and `1`s. The keys are in this order.

- The first key has a length of 1 digit. There is 1 key of this length.
- The next keys have a length of 2 digits. There are 3 keys of this length.
- The next keys have a length of 3 digits. There are 7 keys of this length.
- The next keys have a length of 4 digits. There are 15 keys of this length.
- The order continues in the same way.

The total number of keys is 247. The maximum length of a key is 7 digits. The longest key is `1111111`.

The keys of the same length are in the order of their binary value. The key with only `0`s does not exist. For example, the first keys are as follows.

```
1 01 10 11 001 010 011 100 101 110 111 0001 ...
```

The header can have repeated characters. Each occurrence of a character has its own key.

### Part A — Header Encoding

The program reads a header and one character. The program prints the key of every occurrence of the character in the header. The first key is on the same line as the prompt. Each other key is on a new line.

Example input:

```
n(X+# $90\"?
$
```

Example output:

```
Enter Header:
Character?011
```

The character `#` occurs two times in the header. Each occurrence has its own key.

Example input:

```
n(X+# $90\"?#
#
```

Example output:

```
Enter Header:
Character?001
0010
```

### Part B — Message Decoding

The program reads a header and an encoded message. The program decodes the message. The program prints the decoded message.

The encoded message is a sequence of binary digits. The message has many segments. Each segment starts with the first 3 digits. These 3 digits give the length of the keys in the rest of the segment. The segment ends with a sequence of `0`s of that length. The message ends with the binary string `000`.

For example, the segment `010 10 01 00` has a key length of 2. The keys `10` and `01` give the characters `X` and `(`. The `00` ends the segment.

Example input:

```
n(X+# $90\"?
011001010100000001100111110000101000000
```

Example output:

```
Enter Header:
Enter code:
# 9n"X
```

Example input:

```
:-+ lkC
011011000010101000000
```

Example output:

```
Enter Header:
Enter code:
C++
```

Example input:

```
=>?@A pqrstuv !"#$EFSTCabgh673rs-./01cde92ieo83r
100110010100000101100000010001011010110000010000110000101100010011000000100001111010000
011010000100111100001011011001110000001001101000001111100010000110000101011001001100000
100000100001011011000000011110000101011100000010001000000000
```

Example output:

```
Enter Header:
Enter code:
CS2311 is a great course!
```

### Notes on the Output Format

The program prints the prompts. The program does not print the input again.

The program prints the prompt `Enter Header:` and then a new line. The program prints the prompt `Character?` and then the first key on the same line. The program prints the prompt `Enter code:` and then a new line. The decoded message is on the next line.

The program reads the encoded message from one line or from many lines. The program accepts both ways.
