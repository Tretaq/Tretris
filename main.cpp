#include <iostream>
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
    Board board;
    Piece piece (dist(rng));
    for (int c = 0; c  < BOARD_W; c++) {
        board.set(BOARD_H - 1, c, c % 7 + 1);
    }
    while (true) {
        int key = getch();
        if (key == 'q') {
            break;
        }
        erase();
        board.draw(2,5);
        piece.draw(2,5);
        refresh();
    }
}