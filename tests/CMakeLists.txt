include(FetchContent)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
)
FetchContent_MakeAvailable(doctest)

add_executable(unit_tests
    main.cpp
    test_kvstore.cpp
    ../src/kvstore.cpp
    ../src/command.cpp
    ../src/dispatcher.cpp
)

target_include_directories(unit_tests PRIVATE ../include)
target_link_libraries(unit_tests PRIVATE doctest::doctest)
add_test(NAME AllUnitTests COMMAND unit_tests)