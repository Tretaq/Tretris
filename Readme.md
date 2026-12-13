# Tretris

A terminal Tetris clone written in C++17 with ncurses. It runs entirely in terminal. 

## Demo

https://github.com/Tretaq/Tretris/releases/tag/v1.1.0

![img.png](img.png)

## Features

- All 7 tetrominoes in classic colours
- 7-bag randomizer.
- Simple wall kicks.
- Ghost piece showing where the current piece will land;
- Next-piece preview
- Score, lines and levels: the game speeds up every 10 lines
- Pause, restart and game-over screen 

## Controls

| Key | Action |
|---|---|
| `←` / `a` | Move left |
| `→` / `d` | Move right |
| `↓` / `s` | Soft drop |
| `↑` / `w` | Rotate clockwise |
| `Space` | Hard drop |
| `p` | Pause / resume |
| `r` | Restart (after game over) |
| `q` | Quit |

## Scoring 
| Lines cleared at once | Points | 
| --- | --- | 
| 1 | 100 x level | 
| 2 | 300 x level | 
| 3 | 500 x level | 
| 4 | 800 x level | 

Level up every 10 lines. Fall interval starts at 500 ms ang gets shorter till 100ms.

## Requierements

- A C++17 compiler (g++ or clang++)
- CMake 3.16 or newer 
- The ncurses development library
- A big terminal

## Build and run 

```bash
git clone https://github.com/Tretaq/Tretris.git
cd Tretris
cmake -S . -B build
cmake --build build
./build/tetris
```
## ToDo

- actually its a well made project :> that's why no todos 