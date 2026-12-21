set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

add_executable(sample_stack_queue sample_stack_queue.cpp)
target_link_libraries(sample_stack_queue PRIVATE stack_queue)

add_executable(sample_brackets sample_brackets.cpp)
target_link_libraries(sample_brackets PRIVATE brackets)
