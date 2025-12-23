cmake_minimum_required(VERSION 3.27)
project(orderbook)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(orderbook
    main.cpp
    Orderbook.cpp
)

add_executable(benchmark
    benchmark.cpp
    Orderbook.cpp
)