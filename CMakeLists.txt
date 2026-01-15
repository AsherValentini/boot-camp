cmake_minimum_required(VERSION 3.14)
project(boot-camp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
add_executable(prog
	src/main.cpp
)

