# 🗼 Towers of Hanoi

A terminal-based implementation of the classic Towers of Hanoi puzzle game using C and ncurses.

## What is Towers of Hanoi?

Towers of Hanoi is a mathematical puzzle where you need to move a stack of discs from one tower to another. The catch? You can only move one disc at a time, and you can never place a larger disc on top of a smaller one.

The goal is simple: move all discs from the first tower to the last tower in as few moves as possible.

## Features

- Colorful terminal interface
- Choose between 3-8 discs
- Move counter and minimum moves display
- Input validation (won't let you make illegal moves)
- Restart option

## Requirements

- GCC compiler
- ncurses library

Install ncurses:
```bash
# Ubuntu/Debian
sudo apt-get install libncurses5-dev

# macOS
brew install ncurses

# Arch
sudo pacman -S ncurses
```

## Building and Running
```bash
# Compile
make

# Run
./towersofhanoi

# or
make run

# clean
make clean

```

## Controls

- `1`, `2`, `3` - Select tower (first for source, second for destination)
- `R` - Restart game
- `ESC` - Cancel selection
- `Q` - Quit

## How to Play

1. Choose number of discs (3-8)
2. Press a number to select which tower to move from
3. Press another number to select where to move to
4. The disc will move if it's a valid move
5. Get all discs to tower 3 to win

## Project Structure
```
├── include/          # Header files
├── src/             # Source files
├── Makefile
└── README.md
```

The code is organized into modules:
- `towers` - tower data structure
- `disc` - disc operations (push, pop, move)
- `game` - game logic and rendering

## Minimum Moves

For `n` discs, the minimum number of moves is `2^n - 1`:
- 3 discs → 7 moves
- 4 discs → 15 moves
- 5 discs → 31 moves
- 8 discs → 255 moves

Good luck!
