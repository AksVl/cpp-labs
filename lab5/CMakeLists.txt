cmake_minimum_required(VERSION 3.16)
project(CSVParser)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(csv_parser src/main.cpp)