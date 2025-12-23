cmake_minimum_required(VERSION 3.27)
project(orderbook)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Demo executable
add_executable(demo
    src/main.cpp
    src/Orderbook.cpp
)

# Fetch Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Enable testing
enable_testing()

# Test executable
add_executable(tests
    tests/test_orderbook.cpp
    src/Orderbook.cpp
)

target_link_libraries(tests
    GTest::gtest_main
)

# Discover tests for CTest
include(GoogleTest)
gtest_discover_tests(tests)
