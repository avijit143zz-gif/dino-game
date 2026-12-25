# Dino Game

A terminal version of the Chrome dinosaur game, written in C with ncurses.

## Controls
- Space or Up arrow: jump
- R: restart after game over
- Q: quit

## Features
- Score counter
- Obstacles of two heights
- Gets faster as you play

## Build (Windows, MSYS2 UCRT64, PowerShell)
Install ncurses from an MSYS2 terminal:

    pacman -S mingw-w64-ucrt-x86_64-ncurses

Then build and run. Change `C:\msys64` to your MSYS2 folder:

    gcc dino.c -o dino "-IC:\msys64\ucrt64\include\ncursesw" -DNCURSES_STATIC -lncursesw
    .\dino.exe