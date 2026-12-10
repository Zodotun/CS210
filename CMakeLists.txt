cmake_minimum_required(VERSION 4.3)
project(CS210_GitHub)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(CS210_GitHub
        "Program 2/loadbalancer.cpp"
        "Program 2/loadbalancer.h"
        p2.cpp
        "Program 2/request.h"
        "Program 2/webserver.cpp"
        "Program 2/loadbalancer.cpp")
