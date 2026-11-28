cmake_minimum_required(VERSION 3.10)
project(football_manager C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(football_manager
        main.c player.c stack.c linkedlist.c rating.c complexity.c util.c)

if(NOT MSVC)
    target_compile_options(football_manager PRIVATE -Wall -Wextra)
endif()
