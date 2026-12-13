cmake_minimum_required(VERSION 4.2)
project(Assignment_3)

set(CMAKE_CXX_STANDARD 26)

add_executable(Assignment_3 main.cpp
        XO-Windows.cpp
        XO_Game.cpp
        Infinity_TicTacToe.cpp
        numerical_tictoe.cpp
        Word_TicTacToe.cpp
        FiveByFive_TicTacToe.cpp)

target_link_libraries(Assignment_3 PRIVATE gdi32 user32)

if(NOT CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    configure_file(dic.txt dic.txt COPYONLY)
endif()
