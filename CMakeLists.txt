cmake_minimum_required(VERSION 3.15)
project(tinycache LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(tinycache STATIC src/tinycache.cpp)
target_include_directories(tinycache PUBLIC include)

enable_testing()
add_subdirectory(tests)
