# 🎮 Console Games: Tic-Tac-Toe & 2048

This project is a C++ console application that features two popular and highly addictive games: **Tic-Tac-Toe** and **2048**, seamlessly integrated into a single unified main menu.

## ✨ Features

### 🎲 2048
* **Classic Gameplay:** A standard 4x4 grid where you slide and merge tiles of the same number.
* **Save/Load System:** You can save your current progress at any time and resume it later (uses `saved2048.txt`).
* **Flexible Controls:** Supports both Arrow Keys and `W` `A` `S` `D` inputs.
* **Pause Menu:** Ability to pause the game and easily return to the main menu.

### ❌⭕ Advanced Tic-Tac-Toe
* **Dynamic Mechanic:** Each player can only have a maximum of 3 pieces on the board at a time. Upon placing a 4th piece, the player's oldest piece is removed from the board. (The piece scheduled for removal is marked with a `*`).
* **Score-Based System:** Instead of standard round-based wins, the game uses a continuous scoring system (based on completing rows, columns, or diagonals) until a player reaches the maximum score limit.

## 🛠 Prerequisites & How to Run

To build and run this project, you need a C++ compiler installed on your system (such as GCC/g++).

**Build and Run via Terminal:**
1. Clone the repository or download the `tic-tac-toe-2048-cpp.cpp` file.
2. Compile the code using the following command:
```bash
   g++ tic-tac-toe-2048-cpp.cpp -o games
   
