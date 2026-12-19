# King Me! — Checkers

A local two-player checkers game built in C++ with openFrameworks by Mohamed Rafi Ewais.

## Features

- An 8 × 8 board with mouse-controlled piece selection and movement.
- Alternating turns, diagonal moves, captures, and consecutive jumps.
- King promotion and backward movement for kings.
- Win detection when a player loses all pieces or has no legal moves.
- Press Space to reset the game.

## Controls

Click one of your pieces, then click its destination. After a capture, continue jumping with the same piece when another jump is available. The lighter tan pieces move first.

## Rules used

Regular pieces move and capture forward. Kings can move and capture in either diagonal direction. Taking the first available capture is optional; further jumps with the same piece are required once a capture sequence starts. Promotion ends a regular piece’s capture sequence at the far edge.

## Requirements and setup

This is an openFrameworks application, not a standalone C++ console program. It requires openFrameworks and a compatible C++ development environment. The original project used Xcode on macOS; its exact openFrameworks version was not recorded in the supplied files.

Create a new application using the openFrameworks Project Generator, then replace its generated `src` folder with this repository’s `src` folder. No additional addons are listed in the supplied project. Update the project in the Project Generator so it includes the added Checkers source files. Build and run the generated project using the development environment supported by your openFrameworks installation.

Official setup documentation: https://openframeworks.cc/setup/

## Source files

- `Checkers.hpp`: game class, board state, and declarations.
- `Checkers.cpp`: rendering, movement, captures, promotion, and win detection.
- `ofApp.h` and `ofApp.cpp`: openFrameworks application callbacks.
- `main.cpp`: application entry point.

The source files are preserved from the original submission. This package excludes compiled application files and machine-specific editor state. The game has not been compiled or play-tested as part of this packaging step.
