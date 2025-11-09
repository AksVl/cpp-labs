#include "bit_array.h"
#include <gtest/gtest.h>
#include "BitArray.h"
#include <stdexcept>
#include <algorithm>
#include <sstream>

// Helper function to create BitArray from string (MSB first)
BitArray FromString(const std::string& s) {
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
    EXPECT_TRUE(arr1[0]);  // LSB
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
    arr.push_back(true); // Should trigger new word allocation
    EXPECT_EQ(arr.size(), 65);
    EXPECT_TRUE(arr[64]); // New MSB
}

TEST(BitArrayTest, SetReset) {
    BitArray arr(8);
    
    // Set individual bits
    arr.set(0, true);
    arr.set(3, true);
    arr.set(7, true); // MSB
    EXPECT_EQ(arr.to_string(), "10001001");
    
    // Reset individual bits
    arr.reset(3);
    EXPECT_EQ(arr.to_string(), "10000001");
    
    // Set all bits
    arr.set();
    EXPECT_EQ(arr.to_string(), "11111111");
    EXPECT_TRUE(arr.any());
    EXPECT_FALSE(arr.none());
    
    // Reset all bits
    arr.reset();
    EXPECT_EQ(arr.to_string(), "00000000");
    EXPECT_FALSE(arr.any());
    EXPECT_TRUE(arr.none());
    
    // Out of range operations
    EXPECT_THROW(arr.set(8, true), std::out_of_range);
    EXPECT_THROW(arr.reset(8), std::out_of_range);
    EXPECT_THROW(arr.set(-1, true), std::out_of_range);
    EXPECT_THROW(arr.reset(-1), std::out_of_range);
}

TEST(BitArrayTest, BitAccessAndQueries) {
    BitArray arr = FromString("10101100"); // 8 bits
    
    EXPECT_EQ(arr[0], false); // LSB
    EXPECT_EQ(arr[1], false);
    EXPECT_EQ(arr[2], true);
    EXPECT_EQ(arr[3], true);
    EXPECT_EQ(arr[4], false);
    EXPECT_EQ(arr[5], true);
    EXPECT_EQ(arr[6], false);
    EXPECT_EQ(arr[7], true); // MSB
    
    EXPECT_EQ(arr.count(), 4);
    EXPECT_TRUE(arr.any());
    EXPECT_FALSE(arr.none());
    
    // Out of range access
    EXPECT_THROW(arr[8], std::out_of_range);
    EXPECT_THROW(arr[-1], std::out_of_range);
}

TEST(BitArrayTest, BitwiseOperations) {
    BitArray a = FromString("1010");
    BitArray b = FromString("1100");
    
    // AND
    BitArray c = a & b;
    EXPECT_EQ(c.to_string(), "1000");
    
    // OR
    c = a | b;
    EXPECT_EQ(c.to_string(), "1110");
    
    // XOR
    c = a ^ b;
    EXPECT_EQ(c.to_string(), "0110");
    
    // In-place operations
    a &= b;
    EXPECT_EQ(a.to_string(), "1000");
    
    a = FromString("1010");
    a |= b;
    EXPECT_EQ(a.to_string(), "1110");
    
    a = FromString("1010");
    a ^= b;
    EXPECT_EQ(a.to_string(), "0110");
    
    // NOT
    BitArray d = ~a;
    EXPECT_EQ(d.to_string(), "1001"); // Size preserved
    
    // Size mismatch
    BitArray e(3);
    EXPECT_THROW(a & e, std::invalid_argument);
    EXPECT_THROW(a | e, std::invalid_argument);
    EXPECT_THROW(a ^ e, std::invalid_argument);
    EXPECT_THROW(a &= e, std::invalid_argument);
    EXPECT_THROW(a |= e, std::invalid_argument);
    EXPECT_THROW(a ^= e, std::invalid_argument);
}

TEST(BitArrayTest, Shifts) {
    BitArray arr = FromString("11010011"); // 8 bits
    
    // Left shift by 2
    BitArray shifted = arr << 2;
    EXPECT_EQ(shifted.to_string(), "01001100");
    
    // In-place left shift
    arr <<= 2;
    EXPECT_EQ(arr.to_string(), "01001100");
    
    // Right shift by 3
    shifted = arr >> 3;
    EXPECT_EQ(shifted.to_string(), "00001001");
    
    // In-place right shift
    arr >>= 3;
    EXPECT_EQ(arr.to_string(), "00001001");
    
    // Shift by 0
    EXPECT_EQ((arr << 0).to_string(), "00001001");
    
    // Shift by size (should zero out)
    arr <<= 8;
    EXPECT_EQ(arr.to_string(), "00000000");
    EXPECT_TRUE(arr.none());
    
    // Shift by more than size
    BitArray b(3, 0b101);
    b <<= 5;
    EXPECT_TRUE(b.none());
    
    // Negative shift
    EXPECT_THROW(arr << -1, std::invalid_argument);
    EXPECT_THROW(arr >> -1, std::invalid_argument);
    EXPECT_THROW(arr <<= -1, std::invalid_argument);
    EXPECT_THROW(arr >>= -1, std::invalid_argument);
}

TEST(BitArrayTest, Equality) {
    BitArray a1 = FromString("1010");
    BitArray a2 = FromString("1010");
    BitArray b = FromString("1011");
    BitArray c(3, 0b101);
    
    EXPECT_TRUE(a1 == a2);
    EXPECT_FALSE(a1 == b);
    EXPECT_FALSE(a1 == c);
    
    EXPECT_FALSE(a1 != a2);
    EXPECT_TRUE(a1 != b);
    EXPECT_TRUE(a1 != c);
}

TEST(BitArrayTest, ToString) {
    // Empty array
    BitArray empty;
    EXPECT_EQ(empty.to_string(), "");
    
    // Single bit
    BitArray single(1, 1);
    EXPECT_EQ(single.to_string(), "1");
    
    // Multiple words
    BitArray large(130, 0);
    large.set(0, true);     // LSB
    large.set(64, true);    // First bit of second word
    large.set(129, true);   // MSB
    
    std::string expected(130, '0');
    expected[0] = '1';       // MSB position (index 129)
    expected[129 - 64] = '1'; // Bit 64 (from LSB)
    expected[129] = '1';     // LSB position (index 0)
    
    EXPECT_EQ(large.to_string(), expected);
    
    // Verify MSB/LSB ordering
    BitArray test(4, 0b1001); // Bits: [1,0,0,1] (LSB to MSB)
    EXPECT_EQ(test.to_string(), "1001"); // MSB (index3) first, LSB (index0) last
}

TEST(BitArrayTest, EdgeCases) {
    // Zero-size operations
    BitArray empty;
    EXPECT_THROW(empty[0], std::out_of_range);
    EXPECT_THROW(empty.set(0), std::out_of_range);
    EXPECT_THROW(empty.reset(0), std::out_of_range);
    EXPECT_THROW(empty <<= 1, std::invalid_argument);
    
    // Single bit array
    BitArray single(1);
    single.set(0, true);
    EXPECT_EQ(single.to_string(), "1");
    single <<= 1;
    EXPECT_TRUE(single.none());
    EXPECT_EQ(single.size(), 1); // Size preserved
    
    // Maximum shifts
    BitArray b(64, 0xFFFFFFFFFFFFFFFF);
    b <<= 64;
    EXPECT_TRUE(b.none());
    
    b = BitArray(64, 0xFFFFFFFFFFFFFFFF);
    b >>= 64;
    EXPECT_TRUE(b.none());
    
    // Count with multiple words
    BitArray large(128, 0);
    for (int i = 0; i < 128; i += 2) {
        large.set(i, true);
    }
    EXPECT_EQ(large.count(), 64);
}