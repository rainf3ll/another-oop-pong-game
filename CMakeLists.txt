cmake_minimum_required(VERSION 3.30)
project(pong)

set(CMAKE_CXX_STANDARD 20)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_executable(pong
    main.cpp
    player.h
    player.cpp
    ball.h
    ball.cpp
    game.h
    game.cpp
)
target_link_libraries(pong ${CURSES_LIBRARIES})
