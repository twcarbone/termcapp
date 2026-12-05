FetchContent_MakeAvailable(googletest)

enable_testing()

add_compile_options(
    -Wall
    -Werror
)

add_executable(
    unittests
    util_tests.cpp
)

target_link_libraries(
    unittests
    GTest::gtest_main
    cppcurses
)

include(GoogleTest)

gtest_discover_tests(
    unittests
    NO_PRETTY_VALUES  # This prevents ugly output for parameterized tests
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    PROPERTIES TIMEOUT 10
)
