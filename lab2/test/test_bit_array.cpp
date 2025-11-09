#include "bit_array.h"
#include <algorithm>
#include <gtest/gtest.h>
#include <stdexcept>

// Helper function to create BitArray from string (MSB first)
BitArray FromString(const std::string &s) {
  BitArray arr(static_cast<int>(s.size()));
  for (size_t i = 0; i < s.size(); ++i) {
    // s[0] is MSB (highest index), s[size-1] is LSB (index 0)
    if (s[i] == '1') {
      arr.set(static_cast<int>(s.size() - 1 - i), true);
    }
  }
  return arr;
}

TEST(BitArrayTest, DefaultConstructor) {
  BitArray arr;
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.empty());
  EXPECT_TRUE(arr.none());
  EXPECT_EQ(arr.count(), 0);
  EXPECT_EQ(arr.to_string(), "");
}

TEST(BitArrayTest, SizeConstructor) {
  // Test small size with value
  BitArray arr1(5, 0b1011);
  EXPECT_EQ(arr1.size(), 5);
  EXPECT_FALSE(arr1.empty());
  EXPECT_EQ(arr1.to_string(), "01011"); // MSB first: index4,3,2,1,0

  // Verify individual bits
  EXPECT_TRUE(arr1[0]); // LSB
  EXPECT_TRUE(arr1[1]);
  EXPECT_FALSE(arr1[2]);
  EXPECT_TRUE(arr1[3]);
  EXPECT_FALSE(arr1[4]); // MSB

  // Test with value larger than size
  BitArray arr2(3, 0b1101);
  EXPECT_EQ(arr2.to_string(), "101"); // Only lowest 3 bits

  // Test zero-size
  BitArray arr3(0, 42);
  EXPECT_EQ(arr3.size(), 0);
  EXPECT_TRUE(arr3.empty());

  // Test negative size
  EXPECT_THROW(BitArray(-1, 0), std::invalid_argument);
}

TEST(BitArrayTest, CopyConstructorAndAssignment) {
  BitArray original(8, 0b10101010);
  BitArray copy = original;

  EXPECT_EQ(copy.size(), original.size());
  EXPECT_EQ(copy.count(), original.count());
  EXPECT_EQ(copy.to_string(), "10101010");

  // Modify copy shouldn't affect original
  copy.set(0, false);
  EXPECT_NE(copy.to_string(), original.to_string());
  EXPECT_EQ(original.to_string(), "10101010");
  EXPECT_EQ(copy.to_string(), "10101011"); // Note: LSB changed

  // Self-assignment
  copy = copy;
  EXPECT_EQ(copy.to_string(), "10101011");

  // Assignment after modification
  BitArray another(4, 0b1100);
  copy = another;
  EXPECT_EQ(copy.size(), 4);
  EXPECT_EQ(copy.to_string(), "1100");
}

TEST(BitArrayTest, Swap) {
  BitArray a(5, 0b101);
  BitArray b(3, 0b110);

  std::string a_str = a.to_string();
  std::string b_str = b.to_string();

  a.swap(b);

  EXPECT_EQ(a.size(), 3);
  EXPECT_EQ(b.size(), 5);
  EXPECT_EQ(a.to_string(), b_str);
  EXPECT_EQ(b.to_string(), a_str);

  // Verify no-throw guarantee
  EXPECT_NO_THROW(a.swap(b));
}

TEST(BitArrayTest, Resize) {
  BitArray arr(4, 0b1010);

  // Grow with default value (false)
  arr.resize(6);
  EXPECT_EQ(arr.size(), 6);
  EXPECT_EQ(arr.to_string(), "001010"); // New bits are 0 at MSB side

  // Grow with true value
  arr.resize(8, true);
  EXPECT_EQ(arr.size(), 8);
  EXPECT_EQ(arr.to_string(), "11001010");

  // Shrink
  arr.resize(4);
  EXPECT_EQ(arr.size(), 4);
  EXPECT_EQ(arr.to_string(), "1010"); // Keeps LSBs

  // Clear all bits
  arr.resize(0);
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.empty());

  // Negative size
  EXPECT_THROW(arr.resize(-1), std::invalid_argument);
}

TEST(BitArrayTest, Clear) {
  BitArray arr(8, 0b11110000);
  arr.clear();
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.empty());
  EXPECT_EQ(arr.to_string(), "");
}

TEST(BitArrayTest, PushBack) {
  BitArray arr;
  arr.push_back(true);
  arr.push_back(false);
  arr.push_back(true);

  EXPECT_EQ(arr.size(), 3);
  EXPECT_EQ(arr.to_string(), "101");
  EXPECT_TRUE(arr[0]);
  EXPECT_FALSE(arr[1]);
  EXPECT_TRUE(arr[2]);

  // Push to word boundary
  for (int i = 0; i < 61; ++i) {
    arr.push_back(false);
  }
  EXPECT_EQ(arr.size(), 64);
}