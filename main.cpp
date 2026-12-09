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
            case 'q': return 0;
            case KEY_LEFT : mvprintw(3,2,"LEFT"); break;
            case KEY_RIGHT: mvprintw(3,2,"RIGHT"); break;
            case KEY_UP: mvprintw(3,2,"UP"); break;
            case KEY_DOWN: mvprintw(3,2,"DOWN"); break;
        }
        move(3,0);
        refresh();

    }
}