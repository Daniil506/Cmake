create_executable_project(AllTests)

target_link_libraries(AllTests
    gtest
    gtest_main
    stack
    queue
    list
    DoubleLinkedList
    stack_on_list
    queue_on_list
    dsu
    calculator
    multi_stack
)

add_test(NAME AllTests COMMAND AllTests)

target_include_directories(AllTests PRIVATE ${CMAKE_SOURCE_DIR})