cmake_minimum_required(VERSION 3.16)

project(boggle_solver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(boggle_solver
    main.cpp
    Board.cpp
    Lexicon.cpp
    BoggleSolver.cpp
)

target_include_directories(boggle_solver PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(boggle_solver PRIVATE /W4 /permissive-)
else()
    target_compile_options(boggle_solver PRIVATE -Wall -Wextra -Wpedantic)
endif()