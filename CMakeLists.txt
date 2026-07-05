cmake_minimum_required(VERSION 3.10)

project(LoadSimulator)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(simulator
    src/main.cpp
    src/client.cpp
    src/stats.cpp
    src/socket.cpp
)