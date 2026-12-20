cmake_minimum_required(VERSION 4.1)
project(Tetris)

set(CMAKE_CXX_STANDARD 20)

# Everything except main.cpp: shared by the game and by the unit tests.
set(GAME_SOURCES Point.cpp Screen.cpp Shape.cpp TetrominoShape.cpp Drill.cpp Laser.cpp Board.cpp Player.cpp HumanPlayer.cpp ComputerPlayer.cpp Game.cpp Menu.cpp)

add_executable(Tetris main.cpp ${GAME_SOURCES})

# ---- Unit tests (Google Test) ----
# GTest is downloaded when CMake configures the project (needs internet the first time).
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)   # needed on Windows, harmless on Mac
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(Tests Tests/test.cpp ${GAME_SOURCES})   # gtest_main supplies main()
target_include_directories(Tests PRIVATE . Tests)       # game headers and pch.h
target_link_libraries(Tests GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(Tests)
