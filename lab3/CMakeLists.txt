cmake_minimum_required(VERSION 3.16)
project(Game LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find ncurses library
find_package(PkgConfig REQUIRED)
find_package(Curses REQUIRED)

# Collect source files
file(GLOB_RECURSE SOURCES
    src/*.cpp
    src/rendering/*.cpp
    src/characters/*.cpp
    src/input/*.cpp
    src/map/*.cpp
)

configure_file(${CMAKE_SOURCE_DIR}/src/mapfile.txt ${CMAKE_BINARY_DIR}/mapfile.txt COPYONLY)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Set include directories
target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
)

# Link ncurses library
target_link_libraries(${PROJECT_NAME} ${CURSES_LIBRARIES})