cmake_minimum_required(VERSION 3.12)
project(1b)

set(CMAKE_CXX_STANDARD 20)

# Enable testing
enable_testing()

# Option 1: Use system-installed GTest if available
find_package(GTest)
if(NOT GTest_FOUND)
    # Option 2: Download GTest using a more reliable method
    include(FetchContent)
    
    # Use a simpler approach with a stable GitHub release
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1  # Use a stable release tag
    )
    
    # Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    
    FetchContent_MakeAvailable(googletest)
endif()

# Main executable
set(SRC 
    src/main.cpp 
    src/file_reader.cpp 
    src/csv_writer.cpp 
    src/stats.cpp
)
add_executable(${PROJECT_NAME} ${SRC})

# Test executable
set(TEST_SRC 
    test/test_stats.cpp 
    test/test_file_reader.cpp 
    test/test_csv_writer.cpp
)
add_executable(${PROJECT_NAME}_tests ${TEST_SRC} src/file_reader.cpp src/csv_writer.cpp src/stats.cpp)

# Link test executable with gtest
if(GTest_FOUND)
    target_link_libraries(${PROJECT_NAME}_tests GTest::GTest GTest::Main)
else()
    target_link_libraries(${PROJECT_NAME}_tests gtest gtest_main)
endif()

# Add test
add_test(NAME ${PROJECT_NAME}_tests COMMAND ${PROJECT_NAME}_tests)