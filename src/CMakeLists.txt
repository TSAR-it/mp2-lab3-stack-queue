# Определения шаблонов подключаются из заголовочных файлов.
add_library(stack_queue INTERFACE)
target_include_directories(stack_queue INTERFACE ${PROJECT_SOURCE_DIR}/include)

add_library(brackets STATIC brackets.cpp)
target_link_libraries(brackets PUBLIC stack_queue)
