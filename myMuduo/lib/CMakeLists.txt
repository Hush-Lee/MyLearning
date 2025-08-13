file(GLOB_RECURSE MUDUO_HEADERS "${CMAKE_SOURCE_DIR}/include/*.hpp")
file(GLOB_RECURSE MUDUO_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(MUDUO_LIB STATIC
	${MUDUO_HEADERS}
	${MUDUO_SOURCES}
)

target_include_directories(MUDUO_LIB PUBLIC
	${CMAKE_SOURCE_DIR}/include
)
target_compile_features(MUDUO_LIB PRIVATE cxx_std_20)
