cmake_minimum_required(VERSION 3.16)
project(velocsv VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(velocsv_cli
    src/main.cpp
    src/mmap_reader.cpp
    src/parser.cpp
)

target_compile_options(velocsv_cli PRIVATE -O3 -Wall -Wextra)