cmake_minimum_required(VERSION 3.25)

# Имя проекта
project(Lab4 LANGUAGES CXX)

# Установка стандарта C++26
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Список всех исходных файлов из папки src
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
)

# Создание исполняемого файла
add_executable(Lab4 ${SOURCES})

# Подключение папки include (чтобы в .cpp работало #include "Human.hpp")
target_include_directories(Lab4 PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Предупреждения компилятора (полезно при отладке)
if (MSVC)
    target_compile_options(Lab4 PRIVATE /W4)
else()
    target_compile_options(Lab4 PRIVATE -Wall -Wextra -pedantic)
endif()