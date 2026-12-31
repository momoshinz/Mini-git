cmake_minimum_required(VERSION 3.16)

project(Mini-git LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Mini-git
    src/main.cpp
)

target_include_directories(Mini-git PRIVATE include)

