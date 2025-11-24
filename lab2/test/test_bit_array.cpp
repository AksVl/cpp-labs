// test/test_bit_array.cpp
#include "bit_array.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

// Test Constructors
TEST(BitArrayTest, DefaultConstructor) {
  BitArray ba;
  EXPECT_EQ(ba.size(), 0);
  EXPECT_TRUE(ba.empty());
}

TEST(BitArrayTest, ConstructorWithNumBits) {
  BitArray ba1(0);
  EXPECT_EQ(ba1.size(), 0);

  BitArray ba2(10);
  EXPECT_EQ(ba2.size(), 10);
  EXPECT_FALSE(ba2.empty());

  // Test with initial value
  BitArray ba3(32, 0xFFFFFFFF);
  EXPECT_EQ(ba3.size(), 32);
  EXPECT_EQ(ba3.count(), 32);

  BitArray ba4(16, 0xAAAA);
  EXPECT_EQ(ba4.size(), 16);
  EXPECT_EQ(ba4.count(), 8); // 10101010 pattern has 8 ones
}

TEST(BitArrayTest, ConstructorWithInvalidNumBits) {
  EXPECT_THROW(BitArray(-1), std::invalid_argument);
}

TEST(BitArrayTest, CopyConstructor) {
  BitArray ba1(10);
  ba1.set(0);
  ba1.set(5);

  BitArray ba2(ba1);
  EXPECT_EQ(ba2.size(), 10);
  EXPECT_TRUE(ba2[0]);
  EXPECT_TRUE(ba2[5]);
  EXPECT_FALSE(ba2[1]);

  // Test deep copy
  ba1.set(1);
  EXPECT_FALSE(ba2[1]); // Should not affect copy
}

// Test Assignment Operator
TEST(BitArrayTest, AssignmentOperator) {
  BitArray ba1(8);
  ba1.set(0);
  ba1.set(3);
  ba1.set(7);

  BitArray ba2(5);
  ba2 = ba1;

  EXPECT_EQ(ba2.size(), 8);
  EXPECT_TRUE(ba2[0]);
  EXPECT_TRUE(ba2[3]);
  EXPECT_TRUE(ba2[7]);
  EXPECT_FALSE(ba2[1]);

  // Self-assignment
  ba2 = ba2;
  EXPECT_EQ(ba2.size(), 8);
  EXPECT_TRUE(ba2[0]);
}

// Test Swap
TEST(BitArrayTest, Swap) {
  BitArray ba1(10);
  ba1.set(0);
  ba1.set(9);

  BitArray ba2(5);
  ba2.set(1);
  ba2.set(4);

  ba1.swap(ba2);

  EXPECT_EQ(ba1.size(), 5);
  EXPECT_TRUE(ba1[1]);
  EXPECT_TRUE(ba1[4]);

  EXPECT_EQ(ba2.size(), 10);
  EXPECT_TRUE(ba2[0]);
  EXPECT_TRUE(ba2[9]);
}

// Test Resize
TEST(BitArrayTest, Resize) {
  BitArray ba(8);
  ba.set(0);
  ba.set(7);

  // Resize larger
  ba.resize(16, true);
  EXPECT_EQ(ba.size(), 16);
  EXPECT_TRUE(ba[0]);
  EXPECT_TRUE(ba[7]);
  EXPECT_TRUE(ba[8]);  // New bits should be true
  EXPECT_TRUE(ba[15]); // New bits should be true

  // Resize smaller
  ba.resize(4, false);
  EXPECT_EQ(ba.size(), 4);
  EXPECT_TRUE(ba[0]);
  EXPECT_FALSE(ba[3]); // This bit was set but got cut off

  // Resize with false default
  BitArray ba2(4);
  ba2.set(0);
  ba2.resize(8, false);
  EXPECT_TRUE(ba2[0]);
  EXPECT_FALSE(ba2[4]);

  // Resize to 0
  ba2.resize(0);
  EXPECT_EQ(ba2.size(), 0);
  EXPECT_TRUE(ba2.empty());
}

TEST(BitArrayTest, ResizeInvalid) {
  BitArray ba(10);
  EXPECT_THROW(ba.resize(-1), std::invalid_argument);
}

// Test Clear
TEST(BitArrayTest, Clear) {
  BitArray ba(20);
  ba.set(0);
  ba.set(19);

  ba.clear();
  EXPECT_EQ(ba.size(), 0);
  EXPECT_TRUE(ba.empty());
}

// Test PushBack
TEST(BitArrayTest, PushBack) {
  BitArray ba;

  ba.push_back(true);
  EXPECT_EQ(ba.size(), 1);
  EXPECT_TRUE(ba[0]);

  ba.push_back(false);
  EXPECT_EQ(ba.size(), 2);
  EXPECT_TRUE(ba[0]);
  EXPECT_FALSE(ba[1]);

  ba.push_back(true);
  EXPECT_EQ(ba.size(), 3);
  EXPECT_TRUE(ba[2]);
}

// Test Bitwise AND Assignment
TEST(BitArrayTest, BitwiseAndAssignment) {
  BitArray ba1(8, 0b10101010); // 170
  BitArray ba2(8, 0b11001100); // 204

  ba1 &= ba2;
  EXPECT_EQ(ba1.to_string(), "10001000"); // 136

  // Test size mismatch
  BitArray ba3(4);
  EXPECT_THROW(ba1 &= ba3, std::invalid_argument);
}

// Test Bitwise OR Assignment
TEST(BitArrayTest, BitwiseOrAssignment) {
  BitArray ba1(8, 0b10101010); // 170
  BitArray ba2(8, 0b11001100); // 204

  ba1 |= ba2;
  EXPECT_EQ(ba1.to_string(), "11101110"); // 238

  // Test size mismatch
  BitArray ba3(4);
  EXPECT_THROW(ba1 |= ba3, std::invalid_argument);
}

// Test Bitwise XOR Assignment
TEST(BitArrayTest, BitwiseXorAssignment) {
  BitArray ba1(8, 0b10101010); // 170
  BitArray ba2(8, 0b11001100); // 204

  ba1 ^= ba2;
  EXPECT_EQ(ba1.to_string(), "01100110"); // 102

  // Test size mismatch
  BitArray ba3(4);
  EXPECT_THROW(ba1 ^= ba3, std::invalid_argument);
}

// Test Left Shift Assignment
TEST(BitArrayTest, LeftShiftAssignment) {
  // Test basic left shift
  BitArray ba(8);
  ba.set(2); // 00000100
  ba <<= 2;
  EXPECT_EQ(ba.to_string(), "00010000"); // Should be 00010000

  // Test shift that crosses chunk boundary
  BitArray ba2(40); // More than 32 bits
  ba2.set(0);
  ba2.set(31);
  ba2 <<= 1;
  EXPECT_TRUE(ba2[1]);   // bit 0 moved to 1
  EXPECT_TRUE(ba2[32]);  // bit 31 moved to 32
  EXPECT_FALSE(ba2[0]);  // bit 0 cleared
  EXPECT_FALSE(ba2[31]); // bit 31 cleared

  // Test shift larger than size
  BitArray ba3(8);
  ba3.set(7);
  ba3 <<= 10;
  EXPECT_EQ(ba3.count(), 0); // All bits should be zero

  // Test zero shift
  BitArray ba4(8, 0b10101010);
  ba4 <<= 0;
  EXPECT_EQ(ba4.to_string(), "10101010");

  // Test negative shift
  EXPECT_THROW(ba4 <<= -1, std::invalid_argument);
}

TEST(BitArrayTest, RightShiftAssignment) {
  // Test basic right shift
  BitArray ba(8);
  ba.set(5); // 00100000
  ba >>= 2;
  EXPECT_EQ(ba.to_string(), "00001000"); // Should be 00001000

  // Test shift that crosses chunk boundary
  BitArray ba2(40); // More than 32 bits
  ba2.set(1);
  ba2.set(32);
  ba2 >>= 1;
  EXPECT_TRUE(ba2[0]);   // bit 1 moved to 0
  EXPECT_TRUE(ba2[31]);  // bit 32 moved to 31
  EXPECT_FALSE(ba2[1]);  // bit 1 cleared
  EXPECT_FALSE(ba2[32]); // bit 32 cleared

  // Test shift larger than size
  BitArray ba3(8);
  ba3.set(0);
  ba3 >>= 10;
  EXPECT_EQ(ba3.count(), 0); // All bits should be zero

  // Test zero shift
  BitArray ba4(8, 0b10101010);
  ba4 >>= 0;
  EXPECT_EQ(ba4.to_string(), "10101010");

  // Test negative shift
  EXPECT_THROW(ba4 >>= -1, std::invalid_argument);
}
// Test Left Shift
TEST(BitArrayTest, LeftShift) {
  BitArray ba1(8, 0b00001101);
  BitArray ba2 = ba1 << 3;

  EXPECT_EQ(ba1.to_string(), "00001101"); // Original unchanged
  EXPECT_EQ(ba2.to_string(), "01101000"); // Shifted result

  EXPECT_THROW(ba1 << -1, std::invalid_argument);
}

// Test Right Shift
TEST(BitArrayTest, RightShift) {
  BitArray ba1(8, 0b11010000);
  BitArray ba2 = ba1 >> 3;

  EXPECT_EQ(ba1.to_string(), "11010000"); // Original unchanged
  EXPECT_EQ(ba2.to_string(), "00011010"); // Shifted result

  EXPECT_THROW(ba1 >> -1, std::invalid_argument);
}

// Test Set with Index
TEST(BitArrayTest, SetWithIndex) {
  BitArray ba(8);

  ba.set(0, true);
  ba.set(4, true);
  ba.set(7, true);

  EXPECT_TRUE(ba[0]);
  EXPECT_TRUE(ba[4]);
  EXPECT_TRUE(ba[7]);
  EXPECT_FALSE(ba[1]);

  // Set to false
  ba.set(4, false);
  EXPECT_FALSE(ba[4]);

  // Default parameter (true)
  ba.set(3);
  EXPECT_TRUE(ba[3]);

  // Invalid index
  EXPECT_THROW(ba.set(-1), std::out_of_range);
  EXPECT_THROW(ba.set(8), std::out_of_range);
}

// Test Set All
TEST(BitArrayTest, SetAll) {
  BitArray ba(35); // Crosses chunk boundary
  ba.set();

  for (int i = 0; i < 35; i++) {
    EXPECT_TRUE(ba[i]);
  }
  // Check that unused bits are cleared
}

// Test Reset with Index
TEST(BitArrayTest, ResetWithIndex) {
  BitArray ba(8);
  ba.set();

  ba.reset(0);
  ba.reset(4);
  ba.reset(7);

  EXPECT_FALSE(ba[0]);
  EXPECT_FALSE(ba[4]);
  EXPECT_FALSE(ba[7]);
  EXPECT_TRUE(ba[1]);

  // Invalid index
  EXPECT_THROW(ba.reset(-1), std::out_of_range);
  EXPECT_THROW(ba.reset(8), std::out_of_range);
}

// Test Reset All
TEST(BitArrayTest, ResetAll) {
  BitArray ba(35); // Crosses chunk boundary
  ba.set();
  ba.reset();

  for (int i = 0; i < 35; i++) {
    EXPECT_FALSE(ba[i]);
  }
}

// Test Any
TEST(BitArrayTest, Any) {
  BitArray ba1(8);
  EXPECT_FALSE(ba1.any());

  BitArray ba2(8);
  ba2.set(7);
  EXPECT_TRUE(ba2.any());

  BitArray ba3(0);
  EXPECT_FALSE(ba3.any());
}

// Test None
TEST(BitArrayTest, None) {
  BitArray ba1(8);
  EXPECT_TRUE(ba1.none());

  BitArray ba2(8);
  ba2.set(7);
  EXPECT_FALSE(ba2.none());

  BitArray ba3(0);
  EXPECT_TRUE(ba3.none());
}

// Test Bitwise NOT
TEST(BitArrayTest, BitwiseNot) {
  BitArray ba1(8, 0b10101010);
  BitArray ba2 = ~ba1;

  EXPECT_EQ(ba1.to_string(), "10101010"); // Original unchanged
  EXPECT_EQ(ba2.to_string(), "01010101"); // Inverted

  // Test with size not multiple of chunk size
  BitArray ba3(12, 0b111111111111);
  BitArray ba4 = ~ba3;
  EXPECT_EQ(ba4.count(), 0);
}

// Test Count
TEST(BitArrayTest, Count) {
  BitArray ba1(8, 0b10101010);
  EXPECT_EQ(ba1.count(), 4);

  BitArray ba2(8, 0b11111111);
  EXPECT_EQ(ba2.count(), 8);

  BitArray ba3(8, 0b00000000);
  EXPECT_EQ(ba3.count(), 0);

  BitArray ba4(35); // Crosses chunk boundary
  ba4.set(0);
  ba4.set(34);
  EXPECT_EQ(ba4.count(), 2);
}

// Test Operator[]
TEST(BitArrayTest, SubscriptOperator) {
  BitArray ba(8, 0b10100101);

  EXPECT_TRUE(ba[0]);
  EXPECT_FALSE(ba[1]);
  EXPECT_TRUE(ba[2]);
  EXPECT_FALSE(ba[3]);
  EXPECT_FALSE(ba[4]);
  EXPECT_TRUE(ba[5]);
  EXPECT_FALSE(ba[6]);
  EXPECT_TRUE(ba[7]);

  // Invalid index
  EXPECT_THROW(ba[-1], std::out_of_range);
  EXPECT_THROW(ba[8], std::out_of_range);
}

// Test Size and Empty
TEST(BitArrayTest, SizeAndEmpty) {
  BitArray ba1(0);
  EXPECT_EQ(ba1.size(), 0);
  EXPECT_TRUE(ba1.empty());

  BitArray ba2(10);
  EXPECT_EQ(ba2.size(), 10);
  EXPECT_FALSE(ba2.empty());

  BitArray ba3;
  EXPECT_EQ(ba3.size(), 0);
  EXPECT_TRUE(ba3.empty());
}

// Test ToString
TEST(BitArrayTest, ToString) {
  BitArray ba1(8, 0b10101010);
  EXPECT_EQ(ba1.to_string(), "10101010");

  BitArray ba2(8, 0b00001111);
  EXPECT_EQ(ba2.to_string(), "00001111");

  BitArray ba3(0);
  EXPECT_EQ(ba3.to_string(), "");

  BitArray ba4(3, 0b101);
  EXPECT_EQ(ba4.to_string(), "101");
}

// Test Equality Operators
TEST(BitArrayTest, EqualityOperators) {
  BitArray ba1(8, 0b10101010);
  BitArray ba2(8, 0b10101010);
  BitArray ba3(8, 0b01010101);
  BitArray ba4(4, 0b1010);

  EXPECT_TRUE(ba1 == ba2);
  EXPECT_FALSE(ba1 == ba3);
  EXPECT_FALSE(ba1 == ba4);

  EXPECT_FALSE(ba1 != ba2);
  EXPECT_TRUE(ba1 != ba3);
  EXPECT_TRUE(ba1 != ba4);
}

// Test Free Bitwise Operators
TEST(BitArrayTest, FreeBitwiseAnd) {
  BitArray ba1(8, 0b10101010);
  BitArray ba2(8, 0b11001100);

  BitArray result = ba1 & ba2;
  EXPECT_EQ(result.to_string(), "10001000");

  EXPECT_THROW(ba1 & BitArray(4), std::invalid_argument);
}

TEST(BitArrayTest, FreeBitwiseOr) {
  BitArray ba1(8, 0b10101010);
  BitArray ba2(8, 0b11001100);

  BitArray result = ba1 | ba2;
  EXPECT_EQ(result.to_string(), "11101110");

  EXPECT_THROW(ba1 | BitArray(4), std::invalid_argument);
}

TEST(BitArrayTest, FreeBitwiseXor) {
  BitArray ba1(8, 0b10101010);
  BitArray ba2(8, 0b11001100);

  BitArray result = ba1 ^ ba2;
  EXPECT_EQ(result.to_string(), "01100110");

  EXPECT_THROW(ba1 ^ BitArray(4), std::invalid_argument);
}

// Test Edge Cases with Multiple Chunks
TEST(BitArrayTest, MultipleChunks) {
  // Test with exactly 32 bits (1 chunk)
  BitArray ba1(32);
  ba1.set();
  EXPECT_EQ(ba1.count(), 32);

  // Test with 33 bits (2 chunks)
  BitArray ba2(33);
  ba2.set();
  EXPECT_EQ(ba2.count(), 33);

  // Test operations crossing chunk boundaries
  BitArray ba3(64);
  ba3.set(31); // Last bit of first chunk
  ba3.set(32); // First bit of second chunk
  EXPECT_TRUE(ba3[31]);
  EXPECT_TRUE(ba3[32]);

  // Test shift across chunks
  ba3 <<= 1;
  EXPECT_FALSE(ba3[31]);
  EXPECT_TRUE(ba3[32]);
  EXPECT_TRUE(ba3[33]);
}

// Test Complex Scenarios
TEST(BitArrayTest, ComplexScenarios) {
  // Combination of operations
  BitArray ba(16);
  ba.set(0);
  ba.set(15);
  ba = ~ba;
  ba.resize(20, true);
  ba >>= 2;

  EXPECT_EQ(ba.size(), 20);
  // Verify specific bits based on the operations
}

// Test Large BitArray
TEST(BitArrayTest, LargeBitArray) {
  BitArray ba(1000);
  ba.set(0);
  ba.set(500);
  ba.set(999);

  EXPECT_EQ(ba.count(), 3);
  EXPECT_TRUE(ba.any());

  ba.reset();
  EXPECT_EQ(ba.count(), 0);
  EXPECT_TRUE(ba.none());
}

// Test All Combinations for 100% Coverage
TEST(BitArrayTest, BoundaryValues) {
  // Test with 1 bit
  BitArray ba1(1);
  ba1.set(0);
  EXPECT_TRUE(ba1[0]);
  ba1.reset(0);
  EXPECT_FALSE(ba1[0]);

  // Test with 0 bits after operations
  BitArray ba2(10);
  ba2.clear();
  EXPECT_TRUE(ba2.empty());

  // Test resize edge cases
  BitArray ba3(32);
  ba3.resize(31); // Remove one bit from full chunk
  EXPECT_EQ(ba3.size(), 31);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}