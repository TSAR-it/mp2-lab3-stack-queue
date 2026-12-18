add_library(stack_queue STATIC tstack.cpp tqueue.cpp)
target_include_directories(stack_queue PUBLIC ${PROJECT_SOURCE_DIR}/include)
