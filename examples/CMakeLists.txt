add_compile_options(-Wall -Werror)

add_executable(termcapp_hello_window hello_window/main.cpp)
target_link_libraries(termcapp_hello_window PRIVATE cppcurses)
