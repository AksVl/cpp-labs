# CMakeLists.txt
cmake_minimum_required(VERSION 3.14)
project(csv_parser)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная библиотека (только заголовки)
add_library(csv_parser INTERFACE)
target_include_directories(csv_parser INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Исполняемый файл
add_executable(main src/main.cpp)
target_link_libraries(main csv_parser)

# Настройка тестов
option(BUILD_TESTS "Build tests" ON)

if(BUILD_TESTS)
    # Используем FetchContent для GoogleTest
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    
    # Для Windows: отключаем установку GoogleTest
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    
    FetchContent_MakeAvailable(googletest)
    
    # Тесты
    add_executable(tests test/csv_parser_test.cpp)
    target_link_libraries(tests csv_parser GTest::gtest GTest::gtest_main)
    
    # Добавляем тесты в CTest
    enable_testing()
    add_test(NAME csv_parser_tests COMMAND tests)
endif()