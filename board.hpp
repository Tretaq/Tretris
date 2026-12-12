#pragma once
#include <vector>
#include "Piece.hpp"

constexpr int BOARD_W = 10;
constexpr int BOARD_H = 20;

class Board {
public:
    Board();
    bool inBounds(int row,int col) const;
    int get(int row, int col) const;
    void set(int row, int col, int value);
    void draw(int top, int left) const;
    bool collides(const Piece& piece, int dRow, int dCol) const;
    void lock(const Piece& piece);
    int clearLines();
    bool rowFull(int row) const;
private:
    std::vector<std::vector<int>> cells;
};