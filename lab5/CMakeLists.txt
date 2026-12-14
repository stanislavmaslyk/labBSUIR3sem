cmake_minimum_required(VERSION 3.25)

project(Lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    src/main.cpp
    src/App.cpp
    src/MyString.cpp
    src/Human.cpp
    src/Entrepreneur.cpp
    src/Turist.cpp
    src/Chelnok.cpp
    src/Deque.cpp
    src/Database.cpp
    src/Menu.cpp
    src/ExceptionCodes.cpp
    src/Exception.cpp
    src/InputException.cpp
    src/FileException.cpp
    src/ContainerException.cpp
    src/InputValidator.cpp
)

add_executable(Lab5 ${SOURCES})

target_include_directories(Lab5 PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if (MSVC)
    target_compile_options(Lab5 PRIVATE /W4)
else()
    target_compile_options(Lab5 PRIVATE -Wall -Wextra -pedantic)
endif()