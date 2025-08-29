	include(FetchContent)

	FetchContent_Declare(
	  googletest
	  GIT_REPOSITORY https://github.com/google/googletest.git
	  GIT_TAG v1.15.2
	)
	set(gtest_disable_pthreads OFF)
	set(BUILD_GMOCK OFF)
	FetchContent_GetProperties(googletest)

	add_executable(cpp_test "")
	target_sources(cpp_test PRIVATE
		test_http_parse.cpp
	)
	
	target_link_libraries(cpp_test
		PRIVATE
		gtest
		gtest_main
		MUDUO_LIB
		HTTP_LIB
	)
	target_include_directories(cpp_test
		PUBLIC
		${CMAKE_SOURCE_DIR}/include
		${CMAKE_SOURCE_DIR}/app/http_server
	)
	enable_testing()
	add_test(
		NAME http_test
		COMMAND $<TARGET_FILE:cpp_test>
	)
