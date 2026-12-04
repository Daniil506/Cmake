create_project_lib(queue_on_list)
target_link_libraries(queue_on_list PUBLIC list)
target_include_directories(queue_on_list PUBLIC ${CMAKE_SOURCE_DIR})
