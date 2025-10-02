cmake_minimum_required(VERSION 3.12)
project(1b)

set(CMAKE_CXX_STANDARD 20)

set(SRC src/main.cpp src/file_reader.cpp src/csv_writer.cpp src/stats.cpp)

add_executable(${PROJECT_NAME} ${SRC})