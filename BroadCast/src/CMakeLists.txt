add_executable(BroadCast main.cpp)

target_link_libraries(BroadCast PRIVATE
	thr_list
	thr_channel
	medialib
	mytbf
	Threads::Threads
)
