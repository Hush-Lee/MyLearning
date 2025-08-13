file(GLOB_RECURSE MY_LIB_HEADERS "${CMAKE_SOURCE_DIR}/include/*.hpp")
file(GLOB_RECURSE MY_LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(MY_LIB STATIC
	${MY_LIB_HEADERS}
	${MY_LIB_SOURCES}
)


target_link_libraries(MY_LIB PUBLIC
	${CMAKE_SOURCE_DIR}/include	
)
target_compile_features(MY_LIB PRIVATE cxx_std_20)
