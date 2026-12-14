cmake_minimum_required(VERSION 3.15)

project(lab3 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDART 26)
set(CMAKE_CXX_STANDART_REQUIRED ON)

add_executable(lab3
    src/main.cpp
    src/Human.cpp
    src/MyString.cpp    
)

target_include_directories(lab3 PRIVATE
    include
)
