#include "Piece.hpp"

#include <ncurses.h>

#include "board.hpp"

namespace {
    std::vector<std::vector<int>> shapeFor(int type) {
        switch (type) {
            case 1: return {
                {0,0,0,0},
                    {1,1,1,1},
                    {0,0,0,0},
                        {0,0,0,0,}};
            case 2: return {
                {1,1},
                {1,1}
            };
            case 3: return {
                {0,1,0},
                {1,1,1},
                {0,0,0}
            };
        case 4: return {
            {0,1,1},
            {1,1,0},
            {0,0,0}
        };
        case 5: return {
            {1,1,0},
            {0,1,1},
            {0,0,0}
        };
        case 6: return {
            {1,0,0},
            {1,1,1},
            {0,0,0}
            };
        case 7: return {
            {0,0,1},
            {1,1,1},
            {0,0,0}
        };
        default: return {};
        }
    }
}

Piece::Piece(int type): type_(type), row_(0),col_(0),shape_(shapeFor(type)) {
    int n = static_cast<int>(shape_.size());
    col_ = (BOARD_W - n) /2;
}

void Piece::rotateCW() {
    int n = static_cast<int>(shape().size());
    std::vector<std::vector<int>> rotaded(n,std::vector<int>(n,0));
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            rotaded[c][n-1-r] = shape_[r][c];
        }
    }
    shape_ = rotaded;
}

void Piece::move(int dRow, int dCol){
    row_ += dRow;
    col_ += dCol;
}

void Piece::draw(int top, int left){
    int n = static_cast<int>(shape_.size());
    attron(COLOR_PAIR(type_));
        for (int r = 0 ; r < n ; r++){
            for (int c = 0 ; c < n ; c++){
                if (shape_[r][c] != 0){
                    mvaddstr(top + row_ + r, left + 1 + (col_ + c) * 2,"  ");
                }
            }
        }
    attroff(COLOR_PAIR(type_));
}

int Piece::col() const{
    return col_;
}

int Piece::row() const{
    return row_;
}

int Piece::type() const
{
    return type_;
}

const std::vector<std::vector<int>> Piece::shape() const
{
    return shape_;
}


void Piece::drawPreview(int top, int left) const {
    int n = static_cast<int>(shape_.size());
    attron(COLOR_PAIR(type_));
    for (int r = 0; r < n; r++) {
        for (int c = 0 ; c < n; c++) {
                if (shape_[r][c] != 0) {
                    mvaddstr(top + r, left+c * 2 ,"  ");
                }
        }
    }
    attroff(COLOR_PAIR(type_));
}

void Piece::drawGhost(int top, int left) const {
int n = static_cast<int>(shape_.size());
    attron(COLOR_PAIR(8) | A_DIM);
    for (int r = 0 ; r < n ; r++) {
        for (int c = 0 ; c < n; c++) {
            if (shape_[r][c] != 0) {
                mvaddstr(top + row_, left + 1 + (col_ + c) * 2, "[]");
            }
        }
    }
    attroff(COLOR_PAIR(8) | A_DIM);
}
