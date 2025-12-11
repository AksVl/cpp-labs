cmake_minimum_required(VERSION 3.12)
project(BitArray)

set(CMAKE_CXX_STANDARD 17)

# Enable testing
enable_testing()

# Download GTest
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git  
    GIT_TAG release-1.12.1
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Include directories for all targets
include_directories(src)

# Test executable
add_executable(BitArray_tests 
    test/test_bit_array.cpp
    src/bit_array.cpp
)

# Link with gtest
target_link_libraries(BitArray_tests PRIVATE
    gtest
    gtest_main
)

# Add test
add_test(NAME BitArray_tests COMMAND BitArray_tests)