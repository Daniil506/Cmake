add_executable(calculator_app main.cpp)
target_link_libraries(calculator_app calculator)

if(MSVC)
    target_compile_options(calculator_app PRIVATE /utf-8)
endif()