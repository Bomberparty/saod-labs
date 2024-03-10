cmake_minimum_required(VERSION 3.16)
project(saod-labs C)

set(CMAKE_C_COMPILER gcc)
file(GLOB_RECURSE SOURCE_FILES src/*.c)

set(CMAKE_BINARY_DIR ${CMAKE_SOURCE_DIR}/build)

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR})

add_executable(saod-labs ${SOURCE_FILES})