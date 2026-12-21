add_executable(test_stack_queue test_main.cpp test_tstack.cpp test_tqueue.cpp test_tdeque.cpp test_brackets.cpp)
target_link_libraries(test_stack_queue PRIVATE stack_queue brackets GTest::gtest)

include(GoogleTest)
gtest_discover_tests(test_stack_queue)
