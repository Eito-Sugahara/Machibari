cmake_minimum_required(VERSION 3.21)
project(machibari)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(ACTIONS)
    include(FetchContent)
    FetchContent_Declare(
    	raylib
    	GIT_REPOSITORY https://github.com/raysan5/raylib.git
    	GIT_TAG 6.2
    )
    FetchContent_MakeAvailable(raylib)
else()
    find_package(raylib REQUIRED)
endif()

add_executable(machibari
	src/main.cpp
)

target_link_libraries(machibari PRIVATE
	raylib
)
