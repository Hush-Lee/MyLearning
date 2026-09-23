add_library(medialib STATIC
	medialib.cpp
)

add_library(thr_list STATIC
	thr_list.cpp
)

add_library(thr_channel STATIC
	thr_channel.cpp
)

add_library(mytbf STATIC
	mytbf.cpp
)

target_include_directories(medialib PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}/../include
)
target_include_directories(thr_list PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(thr_channel PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(mytbf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(medialib PUBLIC mytbf)
target_link_libraries(thr_list PUBLIC medialib)
target_link_libraries(thr_channel PUBLIC medialib)

target_link_libraries(medialib PUBLIC Threads::Threads)
target_link_libraries(thr_list PUBLIC Threads::Threads)
target_link_libraries(thr_channel PUBLIC Threads::Threads)
target_link_libraries(mytbf PUBLIC Threads::Threads)
