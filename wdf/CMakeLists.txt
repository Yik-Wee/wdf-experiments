add_library(
    wdf STATIC src/base_node.cpp src/one_ports.cpp src/adaptors.cpp
)

target_include_directories(
    wdf PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(wdf PUBLIC cxx_std_17)
