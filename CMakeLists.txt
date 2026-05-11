#cmake_minimum_required(VERSION 4.0)
#project(untitled1 C)
#
#set(CMAKE_C_STANDARD 99)
#
#add_executable(untitled1 main.c)

cmake_minimum_required(VERSION 3.16)

project(untitled1 C)

set(CMAKE_C_STANDARD 99)

add_executable(untitled1
        main.c
        lib/lodepng.c
)

target_include_directories(untitled1 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/lib
)