cmake_minimum_required(VERSION 3.20)
project(RealChat)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Build server (your existing code)
add_subdirectory(server)

# Build Qt GUI client
add_subdirectory(gui_client)
