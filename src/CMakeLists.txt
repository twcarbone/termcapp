set(CURSES_NEED_NCURSES TRUE)

find_package(Curses REQUIRED)

add_compile_options(
    -Wall
    -Werror
)

add_library(
    cppcurses
    STATIC
    window.cpp
    util.cpp
)

add_executable(
    main
    main.cpp
)

target_include_directories(cppcurses PUBLIC ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/src)
target_include_directories(cppcurses PRIVATE ${CURSES_INCLUDE_DIRS})
target_link_libraries(cppcurses PRIVATE ${CURSES_LIBRARIES})

target_link_libraries(main PUBLIC cppcurses)
