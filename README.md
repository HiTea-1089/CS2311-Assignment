# CS2311 Assignments

This repository contains my work for the CS2311 course. Each assignment lives in its own folder.

## Folders

- `Assignment 1/` — contains two C++ programs (Part A and Part B).

More assignments will be added here later.

## Tools

All programs are written in C++ and can be compiled with any standard C++ compiler such as `g++`.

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

What it does:

1. Checks that the year is at least 1900.
2. Checks that the month is between 1 and 12.
3. Checks that the day is valid, taking leap years into account.
4. Checks that the date is not in the future. If it is today, it prints `Happy Birthday!!`. Otherwise, it prints your birthday in a friendly English format, for example `Your birthday was on 5th May 2003.`
5. Computes your lucky number by adding up all the digits of the date, then repeating the process until only one digit is left.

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

It counts how many different combinations of these coins add up exactly to `n`.

If at least one combination exists, it prints the count. If none exists, it prints `no`.

Example input:

```
2 1 1 1 12
```

Example output:

```
2
```
