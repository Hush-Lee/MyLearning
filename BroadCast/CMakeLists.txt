cmake_minimum_required(VERSION 3.30)
project(BroadCast LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_subdirectory(lib)
add_subdirectory(src)

enable_testing()
add_subdirectory(test)
