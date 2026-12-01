# Platform-dependent code lives here and nowhere else.
# Other modules may only use this module's exported API, never raw POSIX headers.
add_library(muduo_platform STATIC)
add_library(muduo::platform ALIAS muduo_platform)

target_sources(muduo_platform
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            posix/socketOps.cppm
            posix/systemOps.cppm
            posix/epollOps.cppm
            posix/pollOps.cppm
            posix/selectOps.cppm
            posix/threadOps.cppm
            posix/processInfo.cppm
    PRIVATE
        posix/socketOps.cpp
        posix/systemOps.cpp
        posix/epollOps.cpp
        posix/pollOps.cpp
        posix/selectOps.cpp
        posix/threadOps.cpp
        posix/processInfo.cpp
)

target_compile_features(muduo_platform PUBLIC cxx_std_23)
