cmake_minimum_required(VERSION 4.0)
project(lab5_final)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(lab5_final
        file_ops.cc
        input.cc
        lab5.h
        main.cc
        menu.cc
        tasks.cc)
