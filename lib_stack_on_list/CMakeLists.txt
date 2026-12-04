create_project_lib(stack_on_list)
target_link_libraries(stack_on_list PUBLIC list)
target_include_directories(stack_on_list PUBLIC ${CMAKE_SOURCE_DIR})
