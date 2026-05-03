cmake_minimum_required(VERSION 4.2)
project(Oxygen)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(oxygen
  main.cpp
  game/board.cpp
  game/board.h
  game/move.cpp
  game/move.h
  game/movegen.cpp
  game/movegen.h
  game/piece.cpp
  game/piece.h
)

target_include_directories(oxygen PRIVATE ${CMAKE_SOURCE_DIR})

target_compile_options(oxygen PRIVATE -Wall -Wextra -pedantic)
