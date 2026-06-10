cmake_minimum_required(VERSION 3.10)
project(Matrix VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Library
add_library(Matrix STATIC
    Matrix.h
    Matrix.cpp
)

target_include_directories(Matrix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Test executable
add_executable(MatrixTest test.cpp)
target_link_libraries(MatrixTest PRIVATE Matrix)
