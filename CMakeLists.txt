cmake_minimum_required(VERSION 3.16)
project(saod-labs C)

set(CMAKE_C_COMPILER gcc)

file(GLOB_RECURSE SOURCE_FILES src/*.c)

add_executable(saod-labs ${SOURCE_FILES})