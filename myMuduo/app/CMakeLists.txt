file(GLOB_RECURSE HTS_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/http_server/*.hpp")
file(GLOB_RECURSE HTS_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/http_server/*.cpp")
add_executable(http_server ${HTS_HEADERS} ${HTS_SOURCES})

target_include_directories(http_server PUBLIC 
	${CMAKE_SOURCE_DIR}/include
	${CMAKE_CURRENT_SOURCE_DIR}/http_server
)
target_link_libraries(http_server PRIVATE MUDUO_LIB HTTP_LIB)
target_compile_features(http_server PRIVATE cxx_std_20)
