# Snake Game in C

A **classic Snake game** implemented in standard portable C (ISO/IEC 9899:1990).  
The game features dynamic memory management, file-based high score tracking, and optional two-player mode.

---

## Features

- Classic Snake gameplay with customizable board size.
- Supports single-player and two-player modes.
- Dynamic snake length using **linked list** or **2D array**.
- Food generation and score tracking.
- High scores saved to a file (`scores.txt`) for persistent leaderboard.
- Modular function-based design for easy readability and maintenance.
- Standard portable C (ISO/IEC 9899:1990) compatible.

---

## How to Compile and Run

1. Compile the game:

```bash
gcc snake.c -o snake
Run the executable:

./snake
Follow on-screen instructions to play.

Controls
Arrow keys or WASD to move the snake.

Esc or Q to quit the game.

Objective: Eat the food to grow the snake without hitting walls or itself.

File Structure
snake.c – Main game logic and functions.

scores.txt – Stores high scores (created automatically after first game).

Functions included:

Dynamic memory allocation for snake body.

Collision detection with walls and self.

Food generation and consumption logic.

Score calculation and saving.

Optional two-player support.

Notes
The game uses dynamic memory to manage the snake body for flexibility in size.

High scores are appended to a text file (scores.txt) so they persist between sessions.

Designed to be fully console-based, portable across systems supporting standard C.

License
This project is open-source and free to use. Feel free to modify or distribute as needed.
