file(GLOB_RECURSE MUDUO_HEADERS "${CMAKE_SOURCE_DIR}/include/*.hpp")
file(GLOB_RECURSE MUDUO_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

file(GLOB_RECURSE HTTP_HEADERS "${CMAKE_SOURCE_DIR}/include/http/*.hpp")
file(GLOB_RECURSE HTTP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/http/*.cpp")


add_library(MUDUO_LIB STATIC
	${MUDUO_HEADERS}
	${MUDUO_SOURCES}
)

add_library(HTTP_LIB STATIC
	${HTTP_HEADERS}
	${HTTP_SOURCES}
)

target_include_directories(HTTP_LIB PUBLIC
	${CMAKE_SOURCE_DIR}/include
)
target_include_directories(MUDUO_LIB PUBLIC
	${CMAKE_SOURCE_DIR}/include
)
target_compile_features(MUDUO_LIB PRIVATE cxx_std_20)


target_compile_features(HTTP_LIB PRIVATE cxx_std_20)
