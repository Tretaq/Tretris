#include <chrono>
#include <bits/stdc++.h>
#include <ncurses.h>
#include <random>
#include "Piece.hpp"
#include "board.hpp"
#include "terminal.hpp"
#include "bag.hpp"

constexpr int BOARD_TOP = 2;
constexpr int BOARD_LEFT = 5;
constexpr int PANEL_COL = 30;

enum class State {Playing, GameOver, Paused};

int levelFor(int totalLines) {
    return totalLines /10 + 1;
}
int intervalFor(int level) {
    return std::max(100, 550 - level * 50);
}

void initColors() {
    const short bg[8] = {0, COLOR_CYAN, COLOR_YELLOW, COLOR_MAGENTA,COLOR_GREEN,COLOR_RED,COLOR_BLUE,208};
    for (int i = 1; i <= 7 ; i++) {
        init_pair(static_cast<short>(i), COLOR_BLACK, bg[i]);
    }
    init_pair(8, COLOR_BLACK, COLOR_WHITE);
}
bool tryRotate(const Board& board, Piece& piece) {
    Piece rotated = piece;
    rotated.rotateCW();
    const int kicks[][2] = {{0,0}, {0,-1},{0,1},{0,-2},{0,2},{-1,0}};
    for (const auto& k : kicks) {
        Piece c = rotated;
        c.move(k[0],k[1]);
        if (!board.collides(c,0,0)) {
            piece = c;
            return true;
        }
    }
    return false;
}

int main(){
    Terminal terminal;
    initColors();
    Bag bag;
    using Clock = std::chrono::steady_clock;
    auto lastDrop = Clock::now();
    Board board;
    Piece piece (bag.next());
    Piece next(bag.next());
    State state = State::Playing;
    bool running = true;
    int score = 0;
    int totalLines = 0;
    const int lineScores[5] = {0,100,300,500,800};
    auto lockAndSpawn = [&]() {
        board.lock(piece);
        int level = levelFor(totalLines);
        int cleared = board.clearLines();
        totalLines += cleared;
        score += lineScores[std::clamp(cleared,0,4)] * level;
        piece = next;
        next = Piece(bag.next());
        lastDrop = Clock::now();
        return board.collides(piece,0,0);
    };
    auto resetGame = [&]() {
        piece = Piece(bag.next());
        next = Piece(bag.next());
        score = 0;
        totalLines = 0;
        lastDrop = Clock::now();
        board = Board();
        state = State::Playing;
    };
    while (running) {
        int key = getch();
        if (key == 'q') {
            break;
        }
        if (state == State::GameOver) {
            if (key == 'r') resetGame();
        } else if (state == State::Paused) {
          if (key == 'p') {
              state = State::Playing;
              lastDrop = Clock::now();
          }
        } else {
            if (key == 'p') {
                state = State::Paused;

            } else {
                switch (key) {
                    case KEY_LEFT: case 'a': if (!board.collides(piece,0,-1)) piece.move(0,-1);break;
                    case KEY_RIGHT: case 'd':if (!board.collides(piece,0,1)) piece.move(0,1); break;
                    case KEY_DOWN: case 's':
                        if (!board.collides(piece,1,0)) piece.move(1,0);
                        break;
                    case KEY_UP: case 'w': {
                        tryRotate(board,piece);
                        break;
                    }
                    case ' ' :
                        while (!board.collides(piece,1,0)) piece.move(1,0);
                        if (lockAndSpawn()) state = State::GameOver;
                        break;
                }
                if (state == State::Playing) {
                    int intervalMs = intervalFor(levelFor(totalLines));
                    auto now = Clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastDrop).count();
                    if (elapsed >= intervalMs) {
                        if (!board.collides(piece,1,0)) {
                            piece.move(1,0);
                        } else if (lockAndSpawn()) {
                            state = State::GameOver;
                        }
                        lastDrop = now;
                    }
                }
            }
        }
        erase();
        board.draw(BOARD_TOP,BOARD_LEFT);
        if (state != State::GameOver) {
            Piece ghost = piece;
            while (!board.collides(ghost,1,0)) ghost.move(1,0);
            ghost.drawGhost(BOARD_TOP,BOARD_LEFT);
            piece.draw(BOARD_TOP,BOARD_LEFT);
        }
        mvprintw(4,PANEL_COL,"score: %d", score);
        mvprintw(5,PANEL_COL, "lines: %d", totalLines);
        mvprintw(6,PANEL_COL, "level: %d",levelFor(totalLines));
        mvprintw(8,PANEL_COL,"NEXT");
        next.drawPreview(9,PANEL_COL);
        if (state == State::Paused) {
            mvprintw(12, PANEL_COL,"PAUSED");
        }
        if (state == State::GameOver) {
            mvprintw(12,PANEL_COL,"GAME OVER");
            mvprintw(13,PANEL_COL,"r: restart  q: quit");
        }
        refresh();
    }
}