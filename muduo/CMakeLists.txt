cmake_minimum_required(VERSION 3.28)

project(muduo
    VERSION 1.0.0
    DESCRIPTION "C++23 muduo-style network library scaffold using C++ modules"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Poller backend used by muduo.net.poller.factory.
# The three backends always stay in their own directories; this option only
# decides which one the factory imports by default.
set(MUDUO_POLLER "epoll" CACHE STRING "I/O multiplexer backend: epoll, poll or select")
set_property(CACHE MUDUO_POLLER PROPERTY STRINGS epoll poll select)
if(NOT MUDUO_POLLER MATCHES "^(epoll|poll|select)$")
    message(FATAL_ERROR "MUDUO_POLLER must be one of: epoll, poll, select")
endif()

option(MUDUO_BUILD_EXAMPLES "Build the example programs" ON)

add_subdirectory(platform)
add_subdirectory(modules)
add_subdirectory(src)

if(MUDUO_BUILD_EXAMPLES)
    add_subdirectory(examples/httpserver)
endif()
