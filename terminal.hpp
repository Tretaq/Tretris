#pragma once
#include <ncurses.h>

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