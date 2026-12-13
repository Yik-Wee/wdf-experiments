add_executable(test_experiment main.cpp)

target_link_libraries(test_experiment
    PRIVATE
        wdf
)