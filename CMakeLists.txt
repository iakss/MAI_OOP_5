cmake_minimum_required(VERSION 3.14)
project(MAI_OOP_5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDART_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

set(SOURCES
    lib/memory_resource/memory_resource.cpp
)
add_library(memory_resource ${SOURCES})
target_include_directories(memory_resource PUBLIC
    lib/memory_resource
)

add_library(queue INTERFACE)
target_include_directories(queue INTERFACE
    lib/queue
)

add_executable(memory_resource_tests tests/memory_resource.cpp)
target_link_libraries(memory_resource_tests memory_resource queue gtest_main)
target_include_directories(memory_resource_tests PRIVATE
    lib/memory_resource
)
add_executable(queue_tests tests/queue.cpp)
target_link_libraries(queue_tests memory_resource queue gtest_main)
target_include_directories(queue_tests PRIVATE
    lib/queue
    lib/memory_resource
)

include(GoogleTest)
gtest_discover_tests(memory_resource_tests)
gtest_discover_tests(queue_tests)
