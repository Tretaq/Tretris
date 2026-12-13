#include <chrono>
#include <bits/stdc++.h>
#include <ncurses.h>
#include <random>
#include "Piece.hpp"
#include "board.hpp"
#include "terminal.hpp"

// bugs = i dont know why but it dosnt delete some lines sometimes
constexpr int BOARD_TOP = 2;
constexpr int BOARD_LEFT = 5;
constexpr int PANEL_COL = 30;

enum class State {Playing, GameOver};

int levelFor(int totalLines) {
    return totalLines /10 + 1;
}
int intervalFor(int level) {
    return std::max(100, 550 - level * 50);
}

void initColors() {
    const short bg[8] = {0, COLOR_CYAN, COLOR_YELLOW, COLOR_MAGENTA,COLOR_GREEN,COLOR_RED,COLOR_BLUE,208};
    for (int i = 1; i <= 7 ; i++) {
        init_pair(i, COLOR_BLACK, bg[i]);
    }
    init_pair(8, COLOR_BLACK, COLOR_BLACK);
}

int main(){
    Terminal terminal;
    initColors();
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 7);
    using Clock = std::chrono::steady_clock;
    auto lastDrop = Clock::now();
    Board board;
    Piece piece (dist(rng));
    Piece next(dist(rng));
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
        next = Piece(dist(rng));
        lastDrop = Clock::now();
        return board.collides(piece,0,0);
    };
    auto resetGame = [&]() {
        piece = Piece(dist(rng));
        next = Piece(dist(rng));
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
        } else {
            switch (key) {
                case KEY_LEFT: if (!board.collides(piece,0,-1)) piece.move(0,-1);break;
                case KEY_RIGHT:if (!board.collides(piece,0,1)) piece.move(0,1); break;
                case KEY_DOWN:
                    if (!board.collides(piece,1,0)) piece.move(1,0);
                    break;
                case KEY_UP: {
                    Piece rotated = piece;
                    rotated.rotateCW();
                    if (!board.collides(rotated,0,0)) piece = rotated;
                    break;
                }
                case ' ' :
                    while (!board.collides(piece,1,0)) piece.move(1,0);
                    if (lockAndSpawn()) state = State::GameOver;
                    break;
            }
            erase();
            board.draw(BOARD_TOP,BOARD_LEFT);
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


        if (state == State::Playing) piece.draw(2,5);
        mvprintw(4,30,"score: %d", score);
        mvprintw(5,30, "lines: %d", totalLines);
        mvprintw(6,30, "level: %d",levelFor(totalLines));
        mvprintw(8,30,"NEXT");
        next.drawPreview(9,30);
        if (state == State::GameOver) {
            mvprintw(12,30,"GAME OVER");
            mvprintw(13,30,"r: restart  q: quit");
        }

        refresh();
    }
}