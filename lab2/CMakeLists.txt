cmake_minimum_required(VERSION 3.14)
add_executable(BitArrayTests src/bit_array.cpp test/test_bit_array.cpp)
target_link_libraries(BitArrayTests PRIVATE GTest::gtest_main)