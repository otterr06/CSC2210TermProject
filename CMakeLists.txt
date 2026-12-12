cmake_minimum_required(VERSION 4.4)
project(CSC2210TermProject)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(CSC2210TermProject
        Audiobook.cpp
        Audiobook.h
        Book.cpp
        Book.h
        Library.cpp
        Library.h
        LibraryIO.cpp
        LibraryIO.h
        LibraryItem.cpp
        LibraryItem.h
        main.cpp
        Movie.cpp
        Movie.h
        Textbook.cpp
        Textbook.h)