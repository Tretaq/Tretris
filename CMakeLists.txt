cmake_minimum_required(VERSION 3.16)
project(Tetris)

set(CMAKE_CXX_STANDARD 17)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_executable(tetris main.cpp
        board.cpp
        board.hpp
        Piece.cpp
        Piece.hpp)
target_link_libraries(tetris ${CURSES_LIBRARIES})