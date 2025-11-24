#include <cstdint>
#include <string>

class BitArray {

private:
  const int CHUNK_SIZE = 32;
  const int BYTE_SIZE = 8;
  uint32_t *data;
  int bits_num;
  int chunk_num;

public:
  BitArray();
  ~BitArray();

  class BitAccess {
  private:
    uint32_t &byte;
    size_t bit_in_byte;
    BitAccess &operator=(bool value);
    operator bool() const;

  public:
    BitAccess::BitAccess(uint32_t &byte, size_t bit_in_byte);
  };

  BitAccess operator[](int bit);

  // Construct an array of num_bits bits.
  // The lowest sizeof(unsigned long)*8 bits can be initialized from 'value'.
  explicit BitArray(int num_bits, unsigned long value = 0);
  BitArray(const BitArray &b);

  // Swap contents with another BitArray. No-throw guarantee.
  void swap(BitArray &b);

  BitArray &operator=(const BitArray &b);

  // Change the size to num_bits.
  // On growth, new bits are initialized with 'value'.
  void resize(int num_bits, bool value = false);

  // Remove all bits; size becomes 0. Capacity may be released.
  void clear();

  // Append one bit at the end; reallocate if needed.
  void push_back(bool bit);

  // Bitwise ops (sizes must match; otherwise throw std::invalid_argument).
  BitArray &operator&=(const BitArray &b);
  BitArray &operator|=(const BitArray &b);
  BitArray &operator^=(const BitArray &b);

  // Logical shifts with zero fill.
  // Shift left: towards higher indices. Shift right: towards lower
  indices.BitArray &operator<<=(int n);
  BitArray &operator>>=(int n);
  BitArray operator<<(int n) const;
  BitArray operator>>(int n) const;

  // Set bit at index n to 'val'. Throws std::out_of_range on bad index.
  BitArray &set(int n, bool val = true);
  // Set all bits to 1 (true).
  BitArray &set();

  // Reset bit at index n to 0 (false). Throws std::out_of_range on bad
  index.BitArray &reset(int n);
  // Set all bits to 0 (false).
  BitArray &reset();

  // Returns true if there is at least one bit set to 1.
  bool any() const;
  // Returns true if all bits are 0 (or size()==0).
  bool none() const;

  // Bitwise NOT (inversion), size-preserving.
  BitArray operator~() const;

  // Count number of 1-bits. Returns 0..size().
  int count() const;

  // Read-only access to bit at index i. Throws std::out_of_range on bad
  index.bool operator[](int i) const;

  // Number of bits currently stored.
  int size() const;

  // True if size()==0.
  bool empty() const;

  // Return string representation: MSB (index size()-1) first, LSB (index
  // last.
  std::string to_string() const;
};

// Equality: sizes must match and all bits equal.
bool operator==(const BitArray &a, const BitArray &b);
bool operator!=(const BitArray &a, const BitArray &b);

// Free bitwise operators. Throw std::invalid_argument on size mismatch.
BitArray operator&(const BitArray &b1, const BitArray &b2);
BitArray operator|(const BitArray &b1, const BitArray &b2);
BitArray operator^(const BitArray &b1, const BitArray &b2);