cmake_minimum_required(VERSION 3.16)
project(Tretris)

set(CMAKE_CXX_STANDARD 17)
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})
add_executable(Tretris main.cpp)
target_link_libraries(Tretris ${CURSES_LIBRARIES})