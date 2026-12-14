cmake_minimum_required(VERSION 3.16)
project(Assignment_3 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Assignment_3
    main.cpp
    XO_Game.cpp
    Infinity_TicTacToe.cpp
    numerical_tictoe.cpp
    Word_TicTacToe.cpp
    FiveByFive_TicTacToe.cpp
    4x4_Game.cpp
    Memory_Game.cpp
    Pyramid_Game.cpp
    SUS_Game.cpp
    FourInRow_Game.cpp
        Obstacles_Game.cpp
    Ultimate_Game.cpp
        Diamond_Game.cpp
        Misere_Game.cpp
)
if(WIN32)
    target_link_libraries(Assignment_3 PRIVATE gdi32 user32)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/dic.txt")
    configure_file(dic.txt dic.txt COPYONLY)
endif()
