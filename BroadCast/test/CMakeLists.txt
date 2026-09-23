include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(broadcast_test
  test_proto.cpp
  test_mytbf.cpp
)

target_link_libraries(broadcast_test PRIVATE
  mytbf
  medialib
  GTest::gtest_main
  Threads::Threads
)

target_include_directories(broadcast_test PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/../lib
  ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

include(GoogleTest)
gtest_discover_tests(broadcast_test)
