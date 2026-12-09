#include <iostream>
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
            nodelay(stdscr,TRUE);
        }
        ~Terminal() {
            endwin();
        }
    Terminal(const Terminal&) = delete;
        Terminal& operator=(const Terminal&) = delete;
    };
int main(){
    Terminal terminal;

    while (true) {
        int key = getch();
        switch (key) {
            case 'q': break;
            case KEY_LEFT : mvprintw(3,2,"LEFT");
            case KEY_RIGHT: mvprintw(3,2,"RIGHT");
            case KEY_UP: mvprintw(3,2,"UP");
            case KEY_DOWN: mvprintw(3,2,"DOWN");
        }
        move(3,0);
        refresh();

    }
}