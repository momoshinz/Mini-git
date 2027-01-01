cmake_minimum_required(VERSION 3.16)

project(MiniGit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenSSL REQUIRED COMPONENTS Crypto)

add_executable(Mini-git
    src/main.cpp
    src/storage/hash.cpp
    src/storage/blob.cpp
    src/storage/object_store.cpp
    src/storage/tree.cpp
)
target_include_directories(Mini-git PRIVATE include)

target_link_libraries(Mini-git PRIVATE OpenSSL::Crypto)
