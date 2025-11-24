#include "bit_array.h"
#include <algorithm>
#include <stdexcept>

// Default constructor
BitArray::BitArray() : data(nullptr), bits_num(0), chunk_num(0) {}

// Construct an array of num_bits bits.
// The lowest sizeof(unsigned long)*8 bits can be initialized from 'value'.
BitArray::BitArray(int num_bits, unsigned long value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }
  this->bits_num = num_bits;
  this->chunk_num = (num_bits + this->CHUNK_SIZE - 1) / this->CHUNK_SIZE;
  this->data = new uint32_t[this->chunk_num];
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] = 0;
  }
  if (this->chunk_num > 0) {
    this->data[0] = static_cast<uint32_t>(value);
    if (num_bits < CHUNK_SIZE) {
      uint32_t mask = (1ULL << num_bits) - 1;
      this->data[0] &= mask;
    }
    for (int i = 1; i < chunk_num; i++) {
      this->data[i] = 0;
    }
  }
}

BitArray::BitArray(const BitArray &b) {
  this->chunk_num = b.chunk_num;
  this->bits_num = b.bits_num;
  if (chunk_num == 0) {
    this->data = nullptr;
  } else {
    this->data = new uint32_t[chunk_num];
    for (int i = 0; i < chunk_num; i++) {
      this->data[i] = b.data[i];
    }
  }
}

BitArray::~BitArray() { delete[] this->data; }

// Swap contents with another BitArray. No-throw guarantee.
void BitArray::swap(BitArray &b) {
  std::swap(data, b.data);
  std::swap(bits_num, b.bits_num);
  std::swap(chunk_num, b.chunk_num);
}

BitArray &BitArray::operator=(const BitArray &b) {
  BitArray temp(b);
  this->swap(temp);
  return *this;
}

// Change the size to num_bits.
// On growth, new bits are initialized with 'value'.
void BitArray::resize(int num_bits, bool value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }

  int new_chunk_num = (num_bits + this->CHUNK_SIZE - 1) / this->CHUNK_SIZE;
  uint32_t *new_data = new uint32_t[new_chunk_num];
  uint32_t fill_value = value ? ~0U : 0U;

  for (int i = 0; i < new_chunk_num; i++) {
    new_data[i] = fill_value;
  }

  // Copy existing bits
  int bits_to_copy = std::min(this->bits_num, num_bits);
  for (int i = 0; i < bits_to_copy; i++) {
    if ((data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE)) & 1U) {
      new_data[i / this->CHUNK_SIZE] |= 1U << (i % this->CHUNK_SIZE);
    } else {
      new_data[i / this->CHUNK_SIZE] &= ~(1U << (i % this->CHUNK_SIZE));
    }
  }

  delete[] this->data;
  this->data = new_data;
  this->bits_num = num_bits;
  this->chunk_num = new_chunk_num;

  // Clear unused bits in the last chunk
  if (this->chunk_num > 0) {
    int unused_bits = this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE);
    if (unused_bits != this->CHUNK_SIZE) {
      this->data[this->chunk_num - 1] &= ~0U >> unused_bits;
    }
  }
}

// Remove all bits; size becomes 0. Capacity may be released.
void BitArray::clear() {
  delete[] this->data;
  this->data = nullptr;
  this->bits_num = 0;
  this->chunk_num = 0;
}

// Append one bit at the end; reallocate if needed.
void BitArray::push_back(bool bit) {
  resize(this->bits_num + 1);
  set(this->bits_num - 1, bit);
}

// Bitwise ops (sizes must match; otherwise throw std::invalid_argument).
BitArray &BitArray::operator&=(const BitArray &b) {
  if (this->bits_num != b.bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] &= b.data[i];
  }
  return *this;
}

BitArray &BitArray::operator|=(const BitArray &b) {
  if (this->bits_num != b.bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] |= b.data[i];
  }
  return *this;
}

BitArray &BitArray::operator^=(const BitArray &b) {
  if (this->bits_num != b.bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] ^= b.data[i];
  }
  return *this;
}

// Logical shifts with zero fill.
// Shift left: towards higher indices. Shift right: towards lower indices.
// Logical shifts with zero fill.
// Shift left: towards higher indices. Shift right: towards lower indices.
BitArray &BitArray::operator<<=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  if (n == 0)
    return *this;

  // If shifting more than available bits, just zero everything
  if (n >= bits_num) {
    reset();
    return *this;
  }

  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;

  // Handle chunk shifts first
  if (chunk_shifts > 0) {
    // Shift whole chunks
    for (int i = chunk_num - 1; i >= chunk_shifts; i--) {
      data[i] = data[i - chunk_shifts];
    }
    // Zero out the chunks that were shifted from
    for (int i = 0; i < chunk_shifts && i < chunk_num; i++) {
      data[i] = 0;
    }
  }

  // Handle bit shifts
  if (bit_shifts > 0) {
    for (int i = chunk_num - 1; i > 0; i--) {
      data[i] =
          (data[i] << bit_shifts) | (data[i - 1] >> (CHUNK_SIZE - bit_shifts));
    }
    data[0] <<= bit_shifts;
  }

  // Clear unused bits in the last chunk
  if (chunk_num > 0) {
    int bits_in_last_chunk = bits_num % CHUNK_SIZE;
    if (bits_in_last_chunk == 0) {
      bits_in_last_chunk = CHUNK_SIZE;
    }
    uint32_t mask = (1ULL << bits_in_last_chunk) - 1;
    data[chunk_num - 1] &= mask;
  }

  return *this;
}

BitArray &BitArray::operator>>=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  if (n == 0)
    return *this;

  // If shifting more than available bits, just zero everything
  if (n >= bits_num) {
    reset();
    return *this;
  }

  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;

  // Handle chunk shifts first
  if (chunk_shifts > 0) {
    // Shift whole chunks
    for (int i = 0; i < chunk_num - chunk_shifts; i++) {
      data[i] = data[i + chunk_shifts];
    }
    // Zero out the chunks that were shifted from
    for (int i = chunk_num - chunk_shifts; i < chunk_num; i++) {
      data[i] = 0;
    }
  }

  // Handle bit shifts
  if (bit_shifts > 0) {
    for (int i = 0; i < chunk_num - 1; i++) {
      data[i] =
          (data[i] >> bit_shifts) | (data[i + 1] << (CHUNK_SIZE - bit_shifts));
    }
    // For the last chunk, just shift right (no carry from right)
    data[chunk_num - 1] >>= bit_shifts;
  }

  // Clear unused bits in the last chunk
  if (chunk_num > 0) {
    int bits_in_last_chunk = bits_num % CHUNK_SIZE;
    if (bits_in_last_chunk == 0) {
      bits_in_last_chunk = CHUNK_SIZE;
    }
    uint32_t mask = (1ULL << bits_in_last_chunk) - 1;
    data[chunk_num - 1] &= mask;
  }

  return *this;
}

BitArray BitArray::operator<<(int n) const {
  BitArray result(*this);
  result <<= n;
  return result;
}

BitArray BitArray::operator>>(int n) const {
  BitArray result(*this);
  result >>= n;
  return result;
}

// Set bit at index n to 'val'. Throws std::out_of_range on bad index.
BitArray &BitArray::set(int n, bool val) {
  if (n < 0 || n >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  int chunk_idx = n / this->CHUNK_SIZE;
  int bit_idx = n % this->CHUNK_SIZE;
  if (val) {
    this->data[chunk_idx] |= 1U << bit_idx;
  } else {
    this->data[chunk_idx] &= ~(1U << bit_idx);
  }
  return *this;
}

// Set all bits to 1 (true).
BitArray &BitArray::set() {
  for (int i = 0; i < this->chunk_num; ++i) {
    this->data[i] = ~0U;
  }
  // Clear unused bits in the last chunk
  if (this->chunk_num > 0) {
    int unused_bits = this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE);
    if (unused_bits != this->CHUNK_SIZE) {
      this->data[this->chunk_num - 1] &= ~0U >> unused_bits;
    }
  }
  return *this;
}

// Reset bit at index n to 0 (false). Throws std::out_of_range on bad index.
BitArray &BitArray::reset(int n) {
  if (n < 0 || n >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  int chunk_idx = n / this->CHUNK_SIZE;
  int bit_idx = n % this->CHUNK_SIZE;
  this->data[chunk_idx] &= ~(1U << bit_idx);
  return *this;
}

// Set all bits to 0 (false).
BitArray &BitArray::reset() {
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] = 0;
  }
  return *this;
}

// Returns true if there is at least one bit set to 1.
bool BitArray::any() const {
  for (int i = 0; i < this->chunk_num; i++) {
    if (this->data[i] != 0) {
      return true;
    }
  }
  return false;
}

// Returns true if all bits are 0 (or size()==0).
bool BitArray::none() const { return !any(); }

// Bitwise NOT (inversion), size-preserving.
BitArray BitArray::operator~() const {
  BitArray result(*this);
  for (int i = 0; i < result.chunk_num; i++) {
    result.data[i] = ~result.data[i];
  }
  // Clear unused bits in the last chunk
  if (result.chunk_num > 0) {
    int unused_bits = result.CHUNK_SIZE - (result.bits_num % result.CHUNK_SIZE);
    if (unused_bits != result.CHUNK_SIZE) {
      result.data[result.chunk_num - 1] &= ~0U >> unused_bits;
    }
  }
  return result;
}

// Count number of 1-bits. Returns 0..size().
int BitArray::count() const {
  int count = 0;
  for (int i = 0; i < this->bits_num; i++) {
    if ((this->data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE)) & 1U) {
      count++;
    }
  }
  return count;
}

// Read-only access to bit at index i. Throws std::out_of_range on bad index.
bool BitArray::operator[](int i) const {
  if (i < 0 || i >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  return (this->data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE)) & 1U;
}

// Number of bits currently stored.
int BitArray::size() const { return this->bits_num; }

// True if size()==0.
bool BitArray::empty() const { return this->bits_num == 0; }

// Return string representation: MSB (index size()-1) first, LSB (index 0) last.
std::string BitArray::to_string() const {
  std::string result;
  for (int i = bits_num - 1; i >= 0; i--) {
    result += ((*this)[i] ? '1' : '0');
  }
  return result;
}

// Free functions (non-member)

bool operator==(const BitArray &a, const BitArray &b) {
  if (a.size() != b.size()) {
    return false;
  }
  for (int i = 0; i < a.size(); i++) {
    if (a[i] != b[i]) {
      return false;
    }
  }
  return true;
}

bool operator!=(const BitArray &a, const BitArray &b) { return !(a == b); }

BitArray operator&(const BitArray &b1, const BitArray &b2) {
  if (b1.size() != b2.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  BitArray result(b1);
  result &= b2;
  return result;
}

BitArray operator|(const BitArray &b1, const BitArray &b2) {
  if (b1.size() != b2.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  BitArray result(b1);
  result |= b2;
  return result;
}

BitArray operator^(const BitArray &b1, const BitArray &b2) {
  if (b1.size() != b2.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  BitArray result(b1);
  result ^= b2;
  return result;
}