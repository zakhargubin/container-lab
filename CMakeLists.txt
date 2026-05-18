cmake_minimum_required(VERSION 3.23)

project(container_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(container_lab
    src/main.cpp
    src/CsvWriter.cpp
    src/Benchmarks.cpp
)

target_include_directories(container_lab PRIVATE src)

if (MSVC)
    target_compile_options(container_lab PRIVATE /W4)
else()
    target_compile_options(container_lab PRIVATE -Wall -Wextra -Wpedantic)
endif()
