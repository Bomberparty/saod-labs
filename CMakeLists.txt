cmake_minimum_required(VERSION 3.16)

project(saod-labs C)

set(CMAKE_C_COMPILER gcc)

add_library(structs SHARED
    src/lib/ddlist.c
    src/lib/dlist.c
    src/lib/dqueue.c
    src/lib/dstack.c
    src/lib/sdlist.c
    src/lib/slist.c
    src/lib/squeue.c
)
target_include_directories(structs PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/lib")

add_library(utils STATIC
    src/utils/readkey.c
)
target_include_directories(utils PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/utils")


function(add_lab_target LAB_NAME)
    add_executable(${LAB_NAME}
        "src/examples/${LAB_NAME}/main.c"
        "src/examples/${LAB_NAME}/${LAB_NAME}.c"
    )

    target_link_libraries(${LAB_NAME} structs utils)
    target_include_directories(${LAB_NAME} PRIVATE "src/examples/${LAB_NAME}")
endfunction()

add_lab_target(saod_lab_1)
add_lab_target(saod_lab_2)
add_lab_target(saod_lab_3)
add_lab_target(saod_lab_4)
add_lab_target(saod_lab_5)
add_lab_target(saod_lab_6)
add_lab_target(saod_lab_7)
add_lab_target(saod_lab_8)