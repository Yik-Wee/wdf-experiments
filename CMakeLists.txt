cmake_minimum_required(VERSION 3.20)

project(wdf_experiments LANGUAGES C CXX)

add_subdirectory(wdf)
add_subdirectory(experiments/rc_filter)
add_subdirectory(third_party/miniaudio)
