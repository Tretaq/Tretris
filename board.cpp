#include "board.hpp"
#include <ncurses.h>

Board::Board() : cells(BOARD_H,std::vector<int>(BOARD_W,0)) {}

bool Board::inBounds(int row, int col) const {
    return row >= 0 && row < BOARD_H && col >= 0 && col < BOARD_W ;
}

int Board::get(int row, int col) const {
    return cells[row][col];
}

void Board:: set(int row, int col, int value) {
    cells[row][col] = value;
}

void Board::draw(int top, int left) const {
    for (int r = 0; r < BOARD_H; r++) {
        mvaddch(top + r, left ,'|');
        mvaddch(top + r, left + 1 + BOARD_W  * 2, '|');
        for (int c = 0; c < BOARD_W; c++) {
            int value = cells[r][c];
            if (value != 0) {
                attron(COLOR_PAIR(value));
                    mvaddstr(top + r, left + 1 + c * 2, "  ");
                attroff(COLOR_PAIR(value));
            } else {
                mvaddstr(top + r, left + 1 + c * 2, " .");
            }
        }
    }
    mvaddch(top + BOARD_H, left ,'+');
    for (int i = 0; i < BOARD_W * 2; i++ ) {
        mvaddch(top + BOARD_H, left + 1 + i, '-');
    }
    mvaddch(top + BOARD_H, left + 1 + BOARD_W * 2, '+');
}

bool Board::collides(const Piece &piece, int dRow, int dCol) const {
    const auto& shape = piece.shape();
    int n = static_cast<int>(shape.size());
    for (int r = 0 ; r < n ; r++) {
        for (int c = 0 ; c < n  ; c++) {
            if (shape[r][c] == 0) continue;
            int boardRow = r + dRow + piece.row();
            int boardCol = dCol+ c + piece.col();
            if (!inBounds(boardRow,boardCol)|| get(boardRow,boardCol) != 0) {
                return true;
            }
        }
    }
    return false;
}

void Board::lock(const Piece &piece) {
    const auto& shape = piece.shape();
    int n = static_cast<int>(shape.size());
    for (int r = 0 ; r < n ; r++) {
        for (int c = 0 ; c < n ; c++) {
            if ( shape[r][c] == 0) continue;
            set(piece.row() + r, piece.col() + c , piece.type());
        }
    }
}

bool Board::rowFull(int row) const {
    for (int c = BOARD_W -1 ; c >= 0 ; c--) {
        if (cells[row][c] == 0) return false;
    }
    return true;
}

int Board::clearLines() {
    int cleared = 0;
    int r = BOARD_H - 1;
    while (r >= 0) {
        if (rowFull(r)) {
            cells.erase(cells.begin() + r);
            cells.insert(cells.begin(), std::vector<int>(BOARD_W,0));
            cleared++;
        } else {
            r--;
        }
    }
    return cleared;
}

