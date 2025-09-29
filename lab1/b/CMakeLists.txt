cmake_minimum_required(VERSION 3.5.1)
project(1b)

set(SRC src/main.cpp src/file_reader.cpp)

add_executable(${PROJECT_NAME} ${SRC})