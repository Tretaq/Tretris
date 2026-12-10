#include "Piece.hpp"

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
        }
    }
}