cmake_minimum_required(VERSION 3.20)

project(lab3 LANGUAGES CXX)

# C++26 standard
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/Menu.cpp
    src/Human.cpp
    src/Entrepreneur.cpp
    src/Tourist.cpp
    src/Chelnok.cpp
    src/MyString.cpp
)

# Executable
add_executable(lab3 ${SOURCES}
    include/Edit.hpp
    src/Edit.cpp)

# Optional: Set output directory
set_target_properties(lab3 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)