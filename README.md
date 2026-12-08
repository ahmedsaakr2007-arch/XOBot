# XOBot

Tic-tac-toe against a computer player that searches every line with minimax, so it cannot be beaten: the best you can get is a draw. Written as a small C++17 exercise in recursion and game search.

## Build and run

```
g++ -std=c++17 -O2 -o xobot xobot.cpp
./xobot --help
```

Single source file, no dependencies.

## Commands

| Command | Arguments | What it does |
|---|---|---|
| `./xobot` | - | Plays a game. Empty squares show their own number 1-9; type one to play there, `q` to stop |
| `./xobot --demo` | - | Runs the recorded demo game with no typing |
| `./xobot --help` | - | The command list |

## Worked example

The recorded demo, real output of the build above:

```
$ ./xobot --demo
Empty squares show their own number (1-9). Type a number to play there.
You are X, the computer is O.

 1 | 2 | 3
 4 | 5 | 6
 7 | 8 | 9

Human plays 1

 X | 2 | 3
 4 | 5 | 6
 7 | 8 | 9

AI plays 5

 X | 2 | 3
 4 | O | 6
 7 | 8 | 9

Human plays 3

 X | 2 | X
 4 | O | 6
 7 | 8 | 9

AI plays 2

 X | O | X
 4 | O | 6
 7 | 8 | 9

Human plays 7

 X | O | X
 4 | O | 6
 X | 8 | 9

AI plays 8

 X | O | X
 4 | O | 6
 X | O | 9

Result: O wins.
```

The same program played by typing a move, real output:

```
$ printf "5\n" | ./xobot
Empty squares show their own number (1-9). Type a number to play there.
You are X, the computer is O.

 1 | 2 | 3
 4 | 5 | 6
 7 | 8 | 9

Your move (1-9, q to stop): 
 1 | 2 | 3
 4 | X | 6
 7 | 8 | 9

AI plays 1

 O | 2 | 3
 4 | X | 6
 7 | 8 | 9

Your move (1-9, q to stop): 
```

## Data

Nothing is stored. Every run starts from an empty board.

## What it does not do

Only 3x3, no score keeping across games, no difficulty levels, and the AI always plays second.

## Author

Ahmed Sakr - [GitHub](https://github.com/ahmedsaakr2007-arch) - [LinkedIn](https://www.linkedin.com/in/ahmed-sakr-b8b1473a2)
