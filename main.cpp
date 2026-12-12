#include <chrono>
#include <bits/stdc++.h>
#include <ncurses.h>
#include <random>

#include "Piece.hpp"
#include "board.hpp"

class  Terminal{
    public:
        Terminal() {
            initscr();
            start_color();
            cbreak();
            noecho();
            keypad(stdscr,TRUE);
            curs_set(0);
            timeout(16);
        }
        ~Terminal() {
            endwin();
        }
        Terminal(const Terminal&) = delete;
        Terminal& operator=(const Terminal&) = delete;
    };
int main(){
    Terminal terminal;
    for (int i = 1  ; i <= 7; i++) {
        init_pair(i,COLOR_BLACK,i);
    }
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 7);
    using Clock = std::chrono::steady_clock;
    int intervalMs = 500;
    auto lastDrop = Clock::now();
    Board board;
    Piece piece (dist(rng));
    Piece next(dist(rng));
    bool running = true;
    int score = 0;
    int totalLines = 0;
    const int lineScores[5] = {0,100,300,500,800};
    auto lockAndSpawn = [&]() {
        board.lock(piece);
        int cleared = board.clearLines();
        totalLines += cleared;
        score += lineScores[std::clamp(cleared,0,5)];

        piece = next;
        next = Piece(dist(rng));
        piece = Piece(dist(rng));
        lastDrop = Clock::now();
        return board.collides(piece,0,0);
    };
    while (running) {
        int key = getch();
        if (key == 'q') {
            break;
        }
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
                if (lockAndSpawn()) running = false;
                break;
            case '=': intervalMs = std::min(5000, intervalMs + 50); break;;
            case '-': intervalMs = std::max(0,intervalMs - 50); break;
        }
        auto now = Clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastDrop).count();
        if (elapsed >= intervalMs) {
            if (!board.collides(piece,1,0)) {
                piece.move(1,0);
            } else if (lockAndSpawn()) {
                running = false;
            }
            lastDrop = now;
        }
        erase();
        board.draw(2,5);
        piece.draw(2,5);
        mvprintw(1,30, "interval: %d ms", intervalMs);
        mvprintw(4,30,"score: %d", score);
        mvprintw(5,30, "lines: %d", totalLines);
        mvprintw(8,30,"NEXT");
        next.drawPreview(9,30);

        refresh();
    }
}