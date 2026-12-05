# 🃏 502 Card Game – C++ Project

A console-based implementation of the **502 Card Game**, developed using C++ as our Programming Fundamentals (PF) semester project at **FAST-NUCES Islamabad**.

This project was an opportunity to apply four months of programming concepts to a practical application, focusing on game logic, problem-solving, functions, arrays, and structured programming.

## 🎮 Game Modes

The game supports two modes:

- **Player vs Player:** Play against another human player.
- **Player vs Computer:** Challenge the computer with its own card-selection logic.

## ✨ Features

- Interactive main menu.
- Card shuffling and random distribution.
- Seven cards dealt to each player at the beginning.
- Dynamic card display and player turns.
- Legal card validation.
- Special card actions and penalty stacking.
- Computer-based card selection.
- Automatic deck recycling when the draw pile runs out.
- Score calculation and leaderboard.
- Game instructions.

## 🃏 Special Card Rules

| Card | Action |
|---|---|
| 2 | Draw 2 penalty cards |
| 8 | Skip the next player's turn |
| Jack | Demand a suit of your choice |
| Ace of Spades | Draw 5 penalty cards |
| 7 of Hearts | Special round-winning card |

**Winning Condition:** Players must follow the game rules and avoid reaching the 502-point limit. Reaching or exceeding the limit results in a loss.

## 💻 Concepts & Technologies

**Language:** C++

**Programming Concepts:**
- Functions and modular programming
- One-dimensional arrays
- Loops and conditional statements
- Random number generation
- Boolean logic
- Passing arrays to functions
- Game-state management
- Problem-solving and debugging

## 🚀 Getting Started

### Prerequisites
- A C++ compiler (GCC, MinGW, or equivalent).
- Windows operating system.
- A code editor such as Visual Studio Code or Code::Blocks.

### Compilation

Compile the source file using:

```bash
g++ main.cpp -o 502Game
```

### Run the Game

```bash
502Game.exe
```

## 👩‍💻 Developed By

**Mubeen Ahmed**  
Roll No: 26i-3226

**Huda Talal**  
Roll No: 26i-3239

Software Engineering – Section E  
FAST National University of Computer and Emerging Sciences (FAST-NUCES), Islamabad Campus.

## 📚 Course Information

**Course:** Programming Fundamentals (PF)  
**Project:** 502 Card Game  
**Semester:** First Semester

---

*Built with C++, teamwork, logical thinking, and plenty of debugging!*
