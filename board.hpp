#pragma once
#include <vector>

constexpr int BOARD_W = 10;
constexpr int BOARD_H = 20;

class Board {
public:
    Board();
    bool inBounds(int row,int col) const;
    int get(int row, int col) const;
    void set(int row, int col, int value);
    void draw(int top, int left) const;
private:
    std::vector<std::vector<int>> cells;
};