add_executable(rc_filter main.cpp)

target_link_libraries(rc_filter PRIVATE wdf)
target_link_libraries(rc_filter PRIVATE miniaudio)
