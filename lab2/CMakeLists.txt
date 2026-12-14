cmake_minimum_required(VERSION 3.15)

project(lab2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab2 src/MyString.cpp main.cpp)

target_include_directories(lab2 PRIVATE include)

if(MSVC)
    target_compile_options(lab2 PRIVATE /W4)
    target_compile_definitions(lab2 PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(lab2 PRIVATE -Wall -Wextra)
endif()
