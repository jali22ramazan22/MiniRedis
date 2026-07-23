cmake_minimum_required(VERSION 3.20)

project(MiniRedis LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 20)

add_executable(my_app
src/main.cpp
src/kvstore.cpp
src/command.cpp
src/dispatcher.cpp
src/server.cpp
)

target_include_directories(my_app PUBLIC include)

option(BUILD_TESTING "Build the testing suite" ON)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()