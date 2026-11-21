cmake_minimum_required(VERSION 3.21)
project(machibari)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib)

add_executable(machibari
	src/main.cpp
)

target_link_libraries(machibari PRIVATE
	raylib
)
