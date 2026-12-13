#pragma once
#include <vector>

class Piece {
public:
    Piece(int type);
    void move(int dRow, int dCol);
    void draw (int top, int left);
    void rotateCW();
    int type() const;
    int row() const;
    int col() const;
    const std::vector<std::vector<int>> shape() const;
    void drawPreview(int top, int left) const;
    void drawGhost(int top, int left) const ;


private:
    int type_;
    int row_;
    int col_;
    std::vector<std::vector<int>> shape_;
};
