#include "bit_array.h"
#include <stdexcept>

// Construct an array of num_bits bits.
// The lowest sizeof(unsigned long)*8 bits can be initialized from 'value'.
BitArray::BitArray(int num_bits, unsigned long value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }
  this->chunk_num = (num_bits + this->CHUNK_SIZE - 1) / this->CHUNK_SIZE;
  this->data = new uint32_t[this->chunk_num];
  for (int i = 0; i < this->chunk_num - 1; i++) {
    this->data[i] = 0;
  }
  if (this->chunk_num > 0) {
    this->data[0] =
        static_cast<uint32_t>(value) & ((1ULL << std::min(32, num_bits)) - 1);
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
BitArray::swap(BitArray &b) {
  std::swap(data, b.data);
  std::swap(bits_num, b.bits_num);
  std::swap(chunk_num, b.chunk_num);
}

BitArray::BitAccess::BitAccess(uint32_t &byte, size_t bit_in_byte) {
  this->byte = byte;
  this->bit_in_byte = bit_in_byte;
}

BitArray::BitAccess &BitArray::BitAccess::operator=(bool value) {
  if (value) {
    this->byte |= (1 << this->bit_in_byte);
  } else {
    this->byte &= ~(1 << this->bit_in_byte);
  }
  return *this;
}

BitArray::BitAccess::operator bool() const {
  return (this->byte >> this->bit_in_byte) & 1;
}

BitArray::BitAccess BitArray::operator[](int bit) {
  if (bit >= this->bits_num || bit < 0) {
    throw std::out_of_range("invalid bit access");
  }
  return BitAccess(this->data[bit / this->CHUNK_SIZE], bit % this->CHUNK_SIZE);
}

BitArray::BitArray &operator=(const BitArray &b) {
  BitArray temp(b);
  this->swap(temp);
  return *this;
}

// Change the size to num_bits.
// On growth, new bits are initialized with 'value'.
void BitArray::resize(int num_bits, bool value) {
  int new_chunk_num = (num_bits + this->CHUNK_SIZE - 1) / this->CHUNK_SIZE;
  uint32_t *new_data = new uint32_t[new_chunk_num];
  uint32_t *next_chunk_data = value ? ~0UL : 0UL;
  for (int i = 0; i < new_chunk_num; i++) {
    new_data[i] = next_chunk_data;
  }
  int bits_to_copy = std::min(this->bits_num, num_bits);
  for (int i = 0; i < bits_to_copy; i++) {
    if (data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE) & 1UL) {
      new_data[i / this->CHUNK_SIZE] |= 1UL << (i % this->CHUNK_SIZE);
    } else {
      new_data[i / this->CHUNK_SIZE] &= ~(1UL << (i % this->CHUNK_SIZE));
    }
  }
  delete[] this->data;
  this->data = new_data;
  this->bits_num = num_bits;
  this->chunk_num = new_chunk_num;
  uint8_t unused_bits_mask =
      ~0ULL << (this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE));
  this->data[this->chunk_num - 1] &= unused_bits_mask;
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
  if (this->num_of_bits != b.num_of_bits) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] &= b.data[i];
  }
  return *this;
}

BitArray &BitArray::operator|=(const BitArray &b) {
  if (this->num_of_bits != b.num_of_bits) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] |= b.data[i];
  }
  return *this;
}

BitArray &BitArray::operator^=(const BitArray &b) {
  if (this->num_of_bits != b.num_of_bits) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] ^= b.data[i];
  }
  return *this;
}

// Logical shifts with zero fill.
// Shift left: towards higher indices. Shift right: towards lower indices.
BitArray &BitArray::operator<<=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  int chunk_shifts = n / this->CHUNK_SIZE;
  int bit_shifts = n % this->CHUNK_SIZE;
  for (int i = this->chunk_num - 1; i >= chunk_shifts; i--) {
    this->data[i] = this->data[i - chunk_shifts];
  }
  for (int i = 0; i < chunk_shifts; i++) {
    this->data[i] = 0;
  }
  if (bit_shifts > 0) {
    for (int i = this->chunk_num - 1; i > 0; i--) {
      this->data[i] = (this->data[i] << bit_shifts) |
                      (this->data[i - 1] >> (this->CHUNK_SIZE - bit_shifts));
    }
    this->data[0] <<= bit_shifts;
  }
  int unused_bits_mask =
      ~0U << (this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE));
  this->data[this->chunk_num - 1] &= unused_bits_mask;
  return *this;
}

BitArray &BitArray::operator>>=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  int chunk_shifts = n / this->CHUNK_SIZE;
  int bit_shifts = n % this->CHUNK_SIZE;
  for (int i = 0; i < this->chunk_num - chunk_shifts; i++) {
    this->data[i] = this->data[i + chunk_shifts];
  }
  for (int i = 0; i < chunk_shifts; i++) {
    this->data[i] = 0;
  }
  if (bit_shifts > 0) {
    for (int i = this->chunk_num - 1; i > 0; i--) {
      this->data[i] = (this->data[i] >> bit_shifts) |
                      (this->data[i - 1] << (this->CHUNK_SIZE - bit_shifts));
    }
    this->data[this->chunk_num - 1] >>= bit_shifts;
  }
  int unused_bits_mask =
      ~0U << (this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE));
  this->data[this->chunk_num - 1] &= unused_bits_mask;
  return *this;
}

BitArray BitArray::operator<<(int n) const {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  BitArray result = *this;
  result <<= n;
  return result;
}
BitArray BitArray::operator>>(int n) const {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  BitArray result = *this;
  result >>= n;
  return result;
}

// Set bit at index n to 'val'. Throws std::out_of_range on bad index.
BitArray &BitArray::set(int n, bool val) {
  if (n < 0 || n >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  if (val) {
    this->data[n / this->CHUNK_SIZE] |= 1ULL << (n % this->CHUNK_SIZE);
  } else {
    this->data[n / this->CHUNK_SIZE] &= ~(1ULL << (n % this->CHUNK_SIZE));
  }
}
// Set all bits to 1 (true).
BitArray &BitArray::set() {
  for (int i = 0; i < num_elements; ++i)
    bit_array[i] = ~0ULL;

  return *this;
}

// Reset bit at index n to 0 (false). Throws std::out_of_range on bad index.
BitArray &BitArray::reset(int n) {
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] &= 0ULL;
  }
  return *this;
}
// Set all bits to 0 (false).
BitArray &BitArray::reset() {
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] &= 0ULL;
  }
  return *this;
}

// Returns true if there is at least one bit set to 1.
bool BitArray::any() const {
  if (BitArray::count()) {
    return true;
  }
  return false;
}
// Returns true if all bits are 0 (or size()==0).
bool BitArray::none() const {
  if (BitArray::count()) {
    return true;
  }
  return false;
}

// Bitwise NOT (inversion), size-preserving.
BitArray BitArray::operator~() const {
  BitArray result = *this;
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] = ~this->data[i];
  }
}
// Count number of 1-bits. Returns 0..size().
int BitArray::count() const {
  int count = 0;
  for (int i = 0; i < this->bits_num; i++) {
    if ((this->data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE)) & 1ULL) {
      count++;
    }
  }
  return count;
}

// Read-only access to bit at index i. Throws std::out_of_range on bad index.
bool BitArray::operator[](int i) const {}

// Number of bits currently stored.
int BitArray::size() const { return this->bits_num; }

// True if size()==0.
bool BitArray::empty() const { return !this->bits_num; }

// Return string representation: MSB (index size()-1) first, LSB (index 0)
// last.
std::string BitArray::to_string() const {
  // write
  std::string result = "";
  for (int i = bits_num - 1; i >= 0; i--) {
    result += (*this)[i] ? '1' : '0';
  }
  return result;
}

bool BitArray::operator==(const BitArray &a, const BitArray &b) {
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

bool BitArray::operator!=(const BitArray &a, const BitArray &b) {
  return !(a == b);
}

// Free bitwise operators. Throw std::invalid_argument on size mismatch.
BitArray operator&(const BitArray &b1, const BitArray &b2) {
  if (b1.size() == b2.size()) {
    BitArray result = b1;
    result &= b2;
    return result;
  } else {
    throw std::invalid_argument("arrays' size mismatch");
  }
}

BitArray operator|(const BitArray &b1, const BitArray &b2) {
  if (b1.size() == b2.size()) {
    BitArray result = b1;
    result |= b2;
    return result;
  } else {
    throw std::invalid_argument("arrays' size mismatch");
  }
}

BitArray operator^(const BitArray &b1, const BitArray &b2) {
  if (b1.size() == b2.size()) {
    BitArray result = b1;
    result ^= b2;
    return result;
  } else {
    throw std::invalid_argument("arrays' size mismatch");
  }
}