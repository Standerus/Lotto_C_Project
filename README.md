# Lotto C Project

A console-based lottery programme written in C. It generates a main Lotto draw and two Lotto Plus draws, takes the user's numbers, and shows the prize won in each draw. Originally developed in Embarcadero Dev-C++.

## Features

- Generates a main draw and two Lotto Plus draws, each with six numbers and a bonus number from 1 to 47 (the Irish Lotto range).
- Lets the user enter six numbers or have them chosen by quick pick.
- Validates input: rejects non-numeric entries, numbers outside 1–47 and repeated numbers.
- Checks each draw for matches, including the bonus number, and shows the prize tier.
- Lets the user check as many sets of numbers as they like against the same draws.

## Programme Structure

The code is split into small functions:

- `fillUnique()` — fills an array with random numbers that do not repeat (used for every draw and for quick pick).
- `isInArray()` — checks whether a number is already in an array.
- `getUserNumbers()` — reads and validates the user's six numbers.
- `checkDraw()` — counts matches against one draw and prints the prize.
- `askYesNo()` and `clearInput()` — handle Y/N questions and clear leftover input.

The random number generator is seeded with the current time, so each run produces different draws.

## How to Compile

You need a C compiler, such as gcc or Dev-C++.

Open a terminal in the project folder and run:

```bash
gcc lotto.c -o lotto
./lotto
```

On Windows, run `lotto.exe` instead of `./lotto`.
