#include "bit_array.h"
#include <stdexcept>

void BitArray::cleanUnusedBits() {
  if (chunk_num > 0) {
    int used_bits_in_last_chunk = bits_num % CHUNK_SIZE;
    if (used_bits_in_last_chunk > 0) {
      Word mask = (1ULL << used_bits_in_last_chunk) - 1;
      data[chunk_num - 1] &= mask;
    }
  }
}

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
  this->data = new Word[this->chunk_num];
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] = 0;
  }
  if (this->chunk_num > 0) {
    this->data[0] = static_cast<Word>(value);
    this->cleanUnusedBits();
  }
}

BitArray::BitArray(const BitArray &b) {
  this->chunk_num = b.chunk_num;
  this->bits_num = b.bits_num;
  if (chunk_num == 0) {
    this->data = nullptr;
  } else {
    this->data = new Word[chunk_num];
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
  if (num_bits < this->bits_num) {
    this->bits_num = num_bits;
    this->chunk_num = new_chunk_num;
    cleanUnusedBits();
    return;
  }
  if (new_chunk_num > this->chunk_num) {
    Word *new_data = new Word[new_chunk_num];
    for (int i = 0; i < this->chunk_num; i++) {
      new_data[i] = this->data[i];
    }
    Word fill_value = value ? ~0U : 0U;
    for (int i = this->chunk_num; i < new_chunk_num; i++) {
      new_data[i] = fill_value;
    }
    if (value && this->chunk_num > 0) {
      int unused_bits_in_old_last =
          this->CHUNK_SIZE - (this->bits_num % this->CHUNK_SIZE);
      if (unused_bits_in_old_last != this->CHUNK_SIZE) {
        Word mask = (~0U) << (this->bits_num % this->CHUNK_SIZE);
        new_data[this->chunk_num - 1] |= mask;
      }
    }
    delete[] this->data;
    this->data = new_data;
    this->chunk_num = new_chunk_num;
  } else {
    int old_bits_in_last = this->bits_num % this->CHUNK_SIZE;
    int new_bits_in_last = num_bits % this->CHUNK_SIZE;
    if (new_bits_in_last == 0 && num_bits > 0) {
      new_bits_in_last = this->CHUNK_SIZE;
    }
    if (old_bits_in_last < new_bits_in_last) {
      Word mask;
      if (value) {
        mask = ((1ULL << (new_bits_in_last - old_bits_in_last)) - 1)
               << old_bits_in_last;
        this->data[this->chunk_num - 1] |= mask;
      } else {
        mask = ((1ULL << (new_bits_in_last - old_bits_in_last)) - 1)
               << old_bits_in_last;
        this->data[this->chunk_num - 1] &= ~mask;
      }
    }
  }
  this->bits_num = num_bits;
  cleanUnusedBits();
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
  cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator|=(const BitArray &b) {
  if (this->bits_num != b.bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] |= b.data[i];
  }
  cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator^=(const BitArray &b) {
  if (this->bits_num != b.bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  for (int i = 0; i < this->chunk_num; i++) {
    this->data[i] ^= b.data[i];
  }
  cleanUnusedBits();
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

bool BitArray::any() const {
  if (chunk_num == 0) {
    return false;
  }
  for (int i = 0; i < chunk_num - 1; i++) {
    if (data[i] != 0) {
      return true;
    }
  }
  int used_bits_in_last_chunk = bits_num % CHUNK_SIZE;
  if (used_bits_in_last_chunk == 0) {
    return data[chunk_num - 1] != 0;
  } else {
    Word mask = (1ULL << used_bits_in_last_chunk) - 1;
    return (data[chunk_num - 1] & mask) != 0;
  }
}

bool BitArray::none() const { return !any(); }

BitArray BitArray::operator~() const {
  BitArray result(*this);
  for (int i = 0; i < result.chunk_num; i++) {
    result.data[i] = ~result.data[i];
  }
  result.cleanUnusedBits();
  return result;
}

int BitArray::count() const {
  int total_count = 0;
  for (int i = 0; i < chunk_num - 1; i++) {
    Word chunk = data[i];
    while (chunk) {
      total_count++;
      chunk &= chunk - 1;
    }
  }
  if (chunk_num > 0) {
    Word last_chunk = data[chunk_num - 1];
    int used_bits_in_last_chunk = bits_num % CHUNK_SIZE;
    if (used_bits_in_last_chunk > 0) {
      Word mask = (1ULL << used_bits_in_last_chunk) - 1;
      last_chunk &= mask;
    }
    while (last_chunk) {
      total_count++;
      last_chunk &= last_chunk - 1;
    }
  }
  return total_count;
}

bool BitArray::operator[](int i) const {
  if (i < 0 || i >= this->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  return (this->data[i / this->CHUNK_SIZE] >> (i % this->CHUNK_SIZE)) & 1U;
}

int BitArray::size() const { return this->bits_num; }

bool BitArray::empty() const { return this->bits_num == 0; }

std::string BitArray::to_string() const {
  std::string result;
  result.reserve(bits_num);
  if (bits_num == 0) {
    return result;
  }
  for (int chunk_index = chunk_num - 1; chunk_index >= 0; chunk_index--) {
    Word current_chunk = data[chunk_index];
    int start_bit, end_bit;
    if (chunk_index == chunk_num - 1) {
      int used_bits = bits_num % CHUNK_SIZE;
      if (used_bits == 0) {
        used_bits = CHUNK_SIZE;
      }
      start_bit = used_bits - 1;
      end_bit = 0;
    } else {
      start_bit = CHUNK_SIZE - 1;
      end_bit = 0;
    }
    for (int bit_index = start_bit; bit_index >= end_bit; bit_index--) {
      result += (current_chunk & (1ULL << bit_index)) ? '1' : '0';
    }
  }
  return result;
}

bool operator==(const BitArray &a, const BitArray &b) {
  if (a.size() != b.size()) {
    return false;
  }
  int full_chunks = a.bits_num / a.CHUNK_SIZE;
  for (int i = 0; i < full_chunks; i++) {
    if (a.data[i] != b.data[i]) {
      return false;
    }
  }
  int remaining_bits = a.bits_num % a.CHUNK_SIZE;
  if (remaining_bits > 0) {
    Word mask = (1ULL << remaining_bits) - 1;
    if ((a.data[full_chunks] & mask) != (b.data[full_chunks] & mask)) {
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

// jank in last bits
BitArray operator^(const BitArray &b1, const BitArray &b2) {
  if (b1.size() != b2.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  BitArray result(b1);
  result ^= b2;
  return result;
}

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
  cleanUnusedBits();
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
  cleanUnusedBits();
  return *this;
}
