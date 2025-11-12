#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <climits>

#include "bit_array.h"

std::string bits_to_string(const BitArray& b) {
    return b.to_string();
}

// Тест конструкторов и деструктора
TEST(BitArrayTest, ConstructorsAndDestructors) {
    BitArray a; // default
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());

    BitArray b(5);
    EXPECT_EQ(b.size(), 5);
    EXPECT_FALSE(b.any());
    EXPECT_TRUE(b.none());

    BitArray c(4, 0b1011UL);
    EXPECT_EQ(c.size(), 4);
    EXPECT_EQ(c[0], true);
    EXPECT_EQ(c[1], true);
    EXPECT_EQ(c[2], false);
    EXPECT_EQ(c[3], true);

    BitArray d(c);
    EXPECT_EQ(d, c);
}

// Тест присваивания и swap
TEST(BitArrayTest, AssignmentAndSwap) {
    BitArray a(5, 0b10101UL);
    BitArray b(3, 0b110UL);

    BitArray c = a;
    EXPECT_EQ(c, a);

    b = a;
    EXPECT_EQ(b, a);

    BitArray x(4, 0b1111UL);
    BitArray y(4, 0b0000UL);
    x.swap(y);
    EXPECT_EQ(x.to_string(), "0000");
    EXPECT_EQ(y.to_string(), "1111");

    // Self-assignment
    x = x;
    EXPECT_EQ(x.to_string(), "0000");
}

// Тест изменения размера
TEST(BitArrayTest, Resize) {
    BitArray a(3, 0b101UL);
    a.resize(5, true);
    EXPECT_EQ(a.size(), 5);
    EXPECT_EQ(a[0], true);
    EXPECT_EQ(a[1], false);
    EXPECT_EQ(a[2], true);
    EXPECT_EQ(a[3], true);
    EXPECT_EQ(a[4], true);

    a.resize(2);
    EXPECT_EQ(a.size(), 2);
    EXPECT_EQ(a[0], true);
    EXPECT_EQ(a[1], false);
}

// Тест clear()
TEST(BitArrayTest, Clear) {
    BitArray a(5, 0b11111UL);
    a.clear();
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
}

// Тест push_back
TEST(BitArrayTest, PushBack) {
    BitArray a;
    a.push_back(true);
    a.push_back(false);
    a.push_back(true);
    EXPECT_EQ(a.size(), 3);
    EXPECT_EQ(a[0], true);
    EXPECT_EQ(a[1], false);
    EXPECT_EQ(a[2], true);
}

// Тест bitwise AND/OR/XOR (самосогласованность и сброс при несовпадении размеров)
TEST(BitArrayTest, BitwiseOperators) {
    BitArray a(4, 0b1100UL);
    BitArray b(4, 0b1010UL);

    BitArray c = a & b;
    EXPECT_EQ(c.to_string(), "1000");

    BitArray d = a | b;
    EXPECT_EQ(d.to_string(), "1110");

    BitArray e = a ^ b;
    EXPECT_EQ(e.to_string(), "0110");

    // In-place
    BitArray x = a;
    x &= b;
    EXPECT_EQ(x, c);

    x = a;
    x |= b;
    EXPECT_EQ(x, d);

    x = a;
    x ^= b;
    EXPECT_EQ(x, e);

    // Size mismatch — should throw
    BitArray f(3);
    EXPECT_THROW(a & f, std::invalid_argument);
    EXPECT_THROW(a |= f, std::invalid_argument);
    EXPECT_THROW(a ^= f, std::invalid_argument);
}

// Тест shift операторов
TEST(BitArrayTest, ShiftOperators) {
    BitArray a(5, 0b10110UL); // MSB: index 4 -> 1, LSB: index 0 -> 0
    // Binary: [0]=0, [1]=1, [2]=1, [3]=0, [4]=1 -> to_string: "10110"

    BitArray left = a << 2;
    // Should become: [0]=0, [1]=0, [2]=0, [3]=1, [4]=0 → to_string: "01000"
    EXPECT_EQ(left.to_string(), "01000");

    BitArray right = a >> 2;
    // Should become: [0]=1, [1]=1, [2]=0, [3]=0, [4]=0 → to_string: "00011"
    EXPECT_EQ(right.to_string(), "00011");

    // In-place
    BitArray b = a;
    b <<= 2;
    EXPECT_EQ(b, left);

    b = a;
    b >>= 2;
    EXPECT_EQ(b, right);

    // Shift beyond size
    BitArray c = a << 10;
    EXPECT_EQ(c.to_string(), "00000");

    BitArray d = a >> 10;
    EXPECT_EQ(d.to_string(), "00000");
}

// Тест set / reset
TEST(BitArrayTest, SetReset) {
    BitArray a(4);
    a.set(2, true);
    EXPECT_EQ(a[2], true);
    a.set(2, false);
    EXPECT_EQ(a[2], false);

    a.set(); // set all
    for (int i = 0; i < a.size(); ++i) EXPECT_TRUE(a[i]);

    a.reset(1);
    EXPECT_FALSE(a[1]);

    a.reset(); // reset all
    for (int i = 0; i < a.size(); ++i) EXPECT_FALSE(a[i]);

    // Out of range
    BitArray b(3);
    EXPECT_THROW(b.set(5, true), std::out_of_range);
    EXPECT_THROW(b.reset(5), std::out_of_range);
    EXPECT_THROW((void)b[5], std::out_of_range);
}

// Тест any / none / count
TEST(BitArrayTest, AnyNoneCount) {
    BitArray a;
    EXPECT_FALSE(a.any());
    EXPECT_TRUE(a.none());
    EXPECT_EQ(a.count(), 0);

    a.resize(4);
    EXPECT_FALSE(a.any());
    EXPECT_TRUE(a.none());
    EXPECT_EQ(a.count(), 0);

    a.set(2, true);
    EXPECT_TRUE(a.any());
    EXPECT_FALSE(a.none());
    EXPECT_EQ(a.count(), 1);

    a.set();
    EXPECT_EQ(a.count(), 4);
}

// Тест operator~
TEST(BitArrayTest, NotOperator) {
    BitArray a(4, 0b1010UL);
    BitArray b = ~a;
    EXPECT_EQ(b.to_string(), "0101");
    EXPECT_EQ(b.size(), 4);
}

// Тест to_string — MSB first
TEST(BitArrayTest, ToString) {
    BitArray a(5, 0b10110UL); // LSB -> [0]=0, [1]=1, [2]=1, [3]=0, [4]=1
    EXPECT_EQ(a.to_string(), "10110");

    BitArray b(0);
    EXPECT_EQ(b.to_string(), "");

    BitArray c(1, 1);
    EXPECT_EQ(c.to_string(), "1");

    BitArray d(1, 0);
    EXPECT_EQ(d.to_string(), "0");
}

// Тест операторов == / !=
TEST(BitArrayTest, EqualityOperators) {
    BitArray a(4, 0b1010UL);
    BitArray b(4, 0b1010UL);
    BitArray c(4, 0b1110UL);
    BitArray d(5, 0b10101UL);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_FALSE(a == d);

    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != c);
    EXPECT_TRUE(a != d);
}

// Тест size / empty
TEST(BitArrayTest, SizeAndEmpty) {
    BitArray a;
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());

    a.resize(10);
    EXPECT_EQ(a.size(), 10);
    EXPECT_FALSE(a.empty());
}

// Тест оператора []
TEST(BitArrayTest, IndexOperator) {
    BitArray a(4, 0b1100UL);
    EXPECT_EQ(a[0], false);
    EXPECT_EQ(a[1], false);
    EXPECT_EQ(a[2], true);
    EXPECT_EQ(a[3], true);

    // Read-only, so no assignment test needed
    EXPECT_THROW((void)a[10], std::out_of_range);
}