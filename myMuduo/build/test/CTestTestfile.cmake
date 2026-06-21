# CMake generated Testfile for 
# Source directory: C:/Users/Hermes/MyLearning/myMuduo/test
# Build directory: C:/Users/Hermes/MyLearning/myMuduo/build/test
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test([=[http_test]=] "C:/Users/Hermes/MyLearning/myMuduo/build/test/Debug/cpp_test.exe")
  set_tests_properties([=[http_test]=] PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;30;add_test;C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test([=[http_test]=] "C:/Users/Hermes/MyLearning/myMuduo/build/test/Release/cpp_test.exe")
  set_tests_properties([=[http_test]=] PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;30;add_test;C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test([=[http_test]=] "C:/Users/Hermes/MyLearning/myMuduo/build/test/MinSizeRel/cpp_test.exe")
  set_tests_properties([=[http_test]=] PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;30;add_test;C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test([=[http_test]=] "C:/Users/Hermes/MyLearning/myMuduo/build/test/RelWithDebInfo/cpp_test.exe")
  set_tests_properties([=[http_test]=] PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;30;add_test;C:/Users/Hermes/MyLearning/myMuduo/test/CMakeLists.txt;0;")
else()
  add_test([=[http_test]=] NOT_AVAILABLE)
endif()
