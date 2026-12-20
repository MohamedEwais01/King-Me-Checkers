# King Me! Checkers

I built this two-player checkers game in C++ using openFrameworks. Both players use the same mouse and take turns on an 8 × 8 board.

## Double jump and king promotion

| Before | After |
| :---: | :---: |
| ![Tan checker ready to jump](screenshots/before.png) | ![Pink king in the upper-right corner](screenshots/after.png) |

The tan checker jumps over two copper pieces in one turn. It lands in the upper-right corner and turns pink to show that it’s now a king.

## How to play

- Tan moves first. Click a piece, then click its destination.
- Regular pieces move and capture diagonally forward. Kings can also move and capture backward.
- The first capture is optional. Once you start a jump sequence, continue with the same piece until no more jumps are available or the piece becomes a king.
- Press **Space** to restart.

## Winning the game

You win by capturing all opposing pieces or leaving your opponent with no legal moves. Here, the last copper checker is still on the board but cannot move.

<img src="screenshots/blocked.png" alt="Game ends with the last copper checker blocked" width="480">

## Build and run

1. [Set up openFrameworks](https://openframeworks.cc/setup/) for your platform. I used Xcode on macOS.
2. Create a new application with the openFrameworks Project Generator.
3. Replace the generated `src` folder with the one in this repository.
4. Update the project in the Project Generator to include the Checkers files. No extra addons are required.
5. Open the generated project in your IDE, build it, and run it.

## Source files

- [Checkers.cpp](src/Checkers.cpp) and [Checkers.hpp](src/Checkers.hpp): board state, drawing, move validation, captures, promotion, and win detection.
- [ofApp.cpp](src/ofApp.cpp) and [ofApp.h](src/ofApp.h): openFrameworks callbacks for drawing and input.
- [main.cpp](src/main.cpp): application entry point.

**Author:** Mohamed Rafi Ewais
