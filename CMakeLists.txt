cmake_minimum_required(VERSION 4.0)
project(untitled5)

set(CMAKE_CXX_STANDARD 17)

add_executable(untitled5 main.cpp
        Game2048.cpp
        Game2048.h
        FileManager.cpp
        FileManager.h
        Console.cpp
        Console.h)
