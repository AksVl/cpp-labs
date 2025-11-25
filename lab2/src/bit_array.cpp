#include "bit_array.h"
#include <stdexcept>

BitArray::BitArray() {
  this->chunk_num = 0;
  this->bits_num = 0;
  this->data = nullptr;
}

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

void BitArray::resize(int num_bits, bool value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }
  if (num_bits == this->bits_num) {
    return;
  }
  int new_chunk_num = (num_bits + this->CHUNK_SIZE - 1) / this->CHUNK_SIZE;
  if (this->bits_num > num_bits) {
    this->bits_num = num_bits;
    this->chunk_num = new_chunk_num;
    if (this->chunk_num > 0) {
      int unused_bits = this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE);
      if (unused_bits != this->CHUNK_SIZE) {
        this->data[this->chunk_num - 1] &= ~0U >> unused_bits;
      }
    }
    return;
  }
  // later
  uint32_t *new_data = new uint32_t[new_chunk_num];
  uint32_t fill_value = value ? ~0U : 0U;
  for (int i = 0; i < new_chunk_num; i++) {
    new_data[i] = fill_value;
  }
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
}

void BitArray::clear() {
  delete[] this->data;
  this->data = nullptr;
  this->bits_num = 0;
  this->chunk_num = 0;
}

void BitArray::push_back(bool bit) {
  resize(this->bits_num + 1);
  set(this->bits_num - 1, bit);
}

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

BitArray &BitArray::set(int n, bool val) {
  if (n < 0 || n >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  int chunk_index = n / this->CHUNK_SIZE;
  int bit_index = n % this->CHUNK_SIZE;
  if (val) {
    this->data[chunk_index] |= 1U << bit_index;
  } else {
    this->data[chunk_index] &= ~(1U << bit_index);
  }
  return *this;
}

BitArray &BitArray::set() {
  for (int i = 0; i < this->chunk_num; ++i) {
    this->data[i] = ~0U;
  }
  if (this->chunk_num > 0) {
    int unused_bits = this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE);
    if (unused_bits != this->CHUNK_SIZE) {
      this->data[this->chunk_num - 1] &= ~0U >> unused_bits;
    }
  }
  return *this;
}

BitArray &BitArray::reset(int n) {
  if (n < 0 || n >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  int chunk_index = n / this->CHUNK_SIZE;
  int bit_index = n % this->CHUNK_SIZE;
  this->data[chunk_index] &= ~(1U << bit_index);
  return *this;
}

BitArray &BitArray::reset() {
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] = 0;
  }
  return *this;
}
//jank in last bits
bool BitArray::any() const {
  for (int i = 0; i < this->chunk_num; i++) {
    if (this->data[i] != 0) {
      return true;
    }
  }
  return false;
}
//jank in last bits
bool BitArray::none() const { return !any(); }

BitArray BitArray::operator~() const {
  BitArray result(*this);
  for (int i = 0; i < result.chunk_num; i++) {
    result.data[i] = ~result.data[i];
  }
  if (result.chunk_num > 0) {
    int unused_bits = result.CHUNK_SIZE - (result.bits_num % result.CHUNK_SIZE);
    if (unused_bits != result.CHUNK_SIZE) {
      result.data[result.chunk_num - 1] &= ~0U >> unused_bits;
    }
  }
  return result;
}

// count wordwise
int BitArray::count() const {
  int count = 0;
  for (int i = 0; i < this->bits_num; i++) {
    if (((*this)[i]) & 1U) {
      count++;
    }
  }
  return count;
}

bool BitArray::operator[](int i) const {
  if (i < 0 || i >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  return (this->data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE)) & 1U;
}

int BitArray::size() const { return this->bits_num; }

bool BitArray::empty() const { return this->bits_num == 0; }

// a lot of memory accesses, inefficient
std::string BitArray::to_string() const {
  std::string result;
  for (int i = bits_num - 1; i >= 0; i--) {
    result += ((*this)[i] ? '1' : '0');
  }
  return result;
}

// bits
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

//jank in last bits
BitArray operator^(const BitArray &b1, const BitArray &b2) {
  if (b1.size() != b2.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  BitArray result(b1);
  result ^= b2;
  return result;
}
// lsb&msb are switched
BitArray &BitArray::operator<<=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }
  if (n == 0) {
    return *this;
  }
  if (n >= bits_num) {
    reset();
    return *this;
  }

  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;
  if (chunk_shifts > 0) {
    for (int i = chunk_num - 1; i >= chunk_shifts; i--) {
      data[i] = data[i - chunk_shifts];
    }
    for (int i = 0; i < chunk_shifts && i < chunk_num; i++) {
      data[i] = 0;
    }
  }
  if (bit_shifts > 0) {
    for (int i = chunk_num - 1; i > 0; i--) {
      data[i] =
          (data[i] << bit_shifts) | (data[i - 1] >> (CHUNK_SIZE - bit_shifts));
    }
    data[0] <<= bit_shifts;
  }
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
  if (n >= bits_num) {
    reset();
    return *this;
  }
  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;
  if (chunk_shifts > 0) {
    for (int i = 0; i < chunk_num - chunk_shifts; i++) {
      data[i] = data[i + chunk_shifts];
    }
    for (int i = chunk_num - chunk_shifts; i < chunk_num; i++) {
      data[i] = 0;
    }
  }
  if (bit_shifts > 0) {
    for (int i = 0; i < chunk_num - 1; i++) {
      data[i] =
          (data[i] >> bit_shifts) | (data[i + 1] << (CHUNK_SIZE - bit_shifts));
    }
    data[chunk_num - 1] >>= bit_shifts;
  }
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
