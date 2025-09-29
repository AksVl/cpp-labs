cmake_minimum_required(VERSION 3.5.1)
project(1a)

set(SRC src/main.cpp src/module1.cpp src/module2.cpp)

add_executable(${PROJECT_NAME} ${SRC})

set_target_properties(${PROJECT_NAME} PROPERTIES
    OBJECT_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
)