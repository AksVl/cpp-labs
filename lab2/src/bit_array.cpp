#include "bit_array.h"
#include <algorithm>
#include <stdexcept>
#include <string>

const int BitArray::CHUNK_SIZE = BitArrayData::CHUNK_SIZE;

BitArray::BitArray() : data_ptr(std::make_shared<BitArrayData>()) {}

BitArray::BitArray(int num_bits, unsigned long value)
    : data_ptr(std::make_shared<BitArrayData>(num_bits, value)) {}

BitArray::BitArray(const BitArray &b) : data_ptr(b.data_ptr) {}

BitArray::BitArray(BitArray &&x) noexcept : data_ptr(std::move(x.data_ptr)) {}

BitArray::~BitArray() = default;

void BitArray::ensureUnique() {
  if (!data_ptr)
    return;
  if (data_ptr.use_count() > 1) {
    data_ptr = std::make_shared<BitArrayData>(*data_ptr);
  }
}

BitArray &BitArray::operator=(const BitArray &b) {
  if (this != &b) {
    data_ptr = b.data_ptr;
  }
  return *this;
}

BitArray &BitArray::operator=(BitArray &&x) noexcept {
  if (this != &x) {
    data_ptr = std::move(x.data_ptr);
  }
  return *this;
}

void BitArray::swap(BitArray &b) noexcept { std::swap(data_ptr, b.data_ptr); }

void BitArray::resize(int num_bits, bool value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }
  if (num_bits == data_ptr->bits_num) {
    return;
  }
  ensureUnique();
  int new_chunk_num = (num_bits + CHUNK_SIZE - 1) / CHUNK_SIZE;
  if (num_bits < data_ptr->bits_num) {
    data_ptr->bits_num = num_bits;
    data_ptr->chunk_num = new_chunk_num;
    data_ptr->cleanUnusedBits();
    return;
  }
  if (new_chunk_num > data_ptr->chunk_num) {
    Word *new_data = new Word[new_chunk_num];
    for (int i = 0; i < data_ptr->chunk_num; i++) {
      new_data[i] = data_ptr->data[i];
    }
    Word fill_value = value ? ~0U : 0U;
    for (int i = data_ptr->chunk_num; i < new_chunk_num; i++) {
      new_data[i] = fill_value;
    }
    if (value && data_ptr->chunk_num > 0) {
      int unused_bits_in_old_last =
          CHUNK_SIZE - (data_ptr->bits_num % CHUNK_SIZE);
      if (unused_bits_in_old_last != CHUNK_SIZE) {
        Word mask = (~0U) << (data_ptr->bits_num % CHUNK_SIZE);
        new_data[data_ptr->chunk_num - 1] |= mask;
      }
    }
    delete[] data_ptr->data;
    data_ptr->data = new_data;
    data_ptr->chunk_num = new_chunk_num;
  } else {
    int old_bits_in_last = data_ptr->bits_num % CHUNK_SIZE;
    int new_bits_in_last = num_bits % CHUNK_SIZE;
    if (new_bits_in_last == 0 && num_bits > 0) {
      new_bits_in_last = CHUNK_SIZE;
    }
    if (old_bits_in_last < new_bits_in_last) {
      Word mask;
      if (value) {
        mask = ((1ULL << (new_bits_in_last - old_bits_in_last)) - 1)
               << old_bits_in_last;
        data_ptr->data[data_ptr->chunk_num - 1] |= mask;
      } else {
        mask = ((1ULL << (new_bits_in_last - old_bits_in_last)) - 1)
               << old_bits_in_last;
        data_ptr->data[data_ptr->chunk_num - 1] &= ~mask;
      }
    }
  }
  data_ptr->bits_num = num_bits;
  data_ptr->cleanUnusedBits();
}

void BitArray::clear() {
  ensureUnique();
  delete[] data_ptr->data;
  data_ptr->data = nullptr;
  data_ptr->bits_num = 0;
  data_ptr->chunk_num = 0;
}

void BitArray::push_back(bool bit) {
  ensureUnique();
  resize(data_ptr->bits_num + 1);
  set(data_ptr->bits_num - 1, bit);
}

BitArray &BitArray::operator&=(const BitArray &b) {
  if (data_ptr->bits_num != b.data_ptr->bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }
  ensureUnique();
  for (int i = 0; i < data_ptr->chunk_num; i++) {
    data_ptr->data[i] &= b.data_ptr->data[i];
  }
  data_ptr->cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator|=(const BitArray &b) {
  if (data_ptr->bits_num != b.data_ptr->bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }

  ensureUnique();

  for (int i = 0; i < data_ptr->chunk_num; i++) {
    data_ptr->data[i] |= b.data_ptr->data[i];
  }
  data_ptr->cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator^=(const BitArray &b) {
  if (data_ptr->bits_num != b.data_ptr->bits_num) {
    throw std::invalid_argument("arrays' size mismatch");
  }

  ensureUnique();

  for (int i = 0; i < data_ptr->chunk_num; i++) {
    data_ptr->data[i] ^= b.data_ptr->data[i];
  }
  data_ptr->cleanUnusedBits();
  return *this;
}

BitArray &BitArray::set(int n, bool val) {
  if (n < 0 || n >= data_ptr->bits_num) {
    throw std::out_of_range("invalid bit access");
  }

  ensureUnique();

  int chunk_index = n / CHUNK_SIZE;
  int bit_index = n % CHUNK_SIZE;
  if (val) {
    data_ptr->data[chunk_index] |= 1U << bit_index;
  } else {
    data_ptr->data[chunk_index] &= ~(1U << bit_index);
  }
  return *this;
}

BitArray &BitArray::set() {
  ensureUnique();
  for (int i = 0; i < data_ptr->chunk_num; ++i) {
    data_ptr->data[i] = ~0U;
  }
  if (data_ptr->chunk_num > 0) {
    int unused_bits = CHUNK_SIZE - (data_ptr->bits_num % CHUNK_SIZE);
    if (unused_bits != CHUNK_SIZE) {
      data_ptr->data[data_ptr->chunk_num - 1] &= ~0U >> unused_bits;
    }
  }
  return *this;
}

BitArray &BitArray::reset(int n) {
  if (n < 0 || n >= data_ptr->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  ensureUnique();
  int chunk_index = n / CHUNK_SIZE;
  int bit_index = n % CHUNK_SIZE;
  data_ptr->data[chunk_index] &= ~(1U << bit_index);
  return *this;
}

BitArray &BitArray::reset() {
  ensureUnique();
  for (int i = 0; i < data_ptr->chunk_num; i++) {
    data_ptr->data[i] = 0;
  }
  return *this;
}

bool BitArray::any() const {
  if (!data_ptr || data_ptr->chunk_num == 0)
    return false;

  for (int i = 0; i < data_ptr->chunk_num - 1; i++) {
    if (data_ptr->data[i] != 0)
      return true;
  }
  int used_bits_in_last_chunk = data_ptr->bits_num % CHUNK_SIZE;
  if (used_bits_in_last_chunk == 0) {
    return data_ptr->data[data_ptr->chunk_num - 1] != 0;
  } else {
    Word mask = (1ULL << used_bits_in_last_chunk) - 1;
    return (data_ptr->data[data_ptr->chunk_num - 1] & mask) != 0;
  }
}

bool BitArray::none() const { return !any(); }

BitArray BitArray::operator~() const {
  BitArray result(*this);
  result.ensureUnique();
  for (int i = 0; i < result.data_ptr->chunk_num; i++) {
    result.data_ptr->data[i] = ~result.data_ptr->data[i];
  }
  result.data_ptr->cleanUnusedBits();
  return result;
}

int BitArray::count() const {
  if (!data_ptr)
    return 0;

  int total_count = 0;
  for (int i = 0; i < data_ptr->chunk_num - 1; i++) {
    Word chunk = data_ptr->data[i];
    while (chunk) {
      total_count++;
      chunk &= chunk - 1;
    }
  }
  if (data_ptr->chunk_num > 0) {
    Word last_chunk = data_ptr->data[data_ptr->chunk_num - 1];
    int used_bits_in_last_chunk = data_ptr->bits_num % CHUNK_SIZE;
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
  if (!data_ptr)
    throw std::out_of_range("BitArray is empty");
  if (i < 0 || i >= data_ptr->bits_num) {
    throw std::out_of_range("invalid bit access");
  }
  return (data_ptr->data[i / CHUNK_SIZE] >> (i % CHUNK_SIZE)) & 1U;
}

int BitArray::size() const { return data_ptr ? data_ptr->bits_num : 0; }

bool BitArray::empty() const { return size() == 0; }

std::string BitArray::to_string() const {
  if (!data_ptr || data_ptr->bits_num == 0)
    return "";
  std::string result;
  result.reserve(data_ptr->bits_num);
  for (int chunk_index = data_ptr->chunk_num - 1; chunk_index >= 0;
       chunk_index--) {
    Word current_chunk = data_ptr->data[chunk_index];
    int start_bit, end_bit;
    if (chunk_index == data_ptr->chunk_num - 1) {
      int used_bits = data_ptr->bits_num % CHUNK_SIZE;
      if (used_bits == 0)
        used_bits = CHUNK_SIZE;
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

BitArray &BitArray::operator<<=(int n) {
  if (n < 0)
    throw std::invalid_argument("negative bits to shift");
  if (n == 0)
    return *this;
  ensureUnique();
  if (n >= data_ptr->bits_num) {
    reset();
    return *this;
  }
  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;
  if (chunk_shifts > 0) {
    for (int i = data_ptr->chunk_num - 1; i >= chunk_shifts; i--) {
      data_ptr->data[i] = data_ptr->data[i - chunk_shifts];
    }
    for (int i = 0; i < chunk_shifts && i < data_ptr->chunk_num; i++) {
      data_ptr->data[i] = 0;
    }
  }
  if (bit_shifts > 0) {
    for (int i = data_ptr->chunk_num - 1; i > 0; i--) {
      data_ptr->data[i] = (data_ptr->data[i] << bit_shifts) |
                          (data_ptr->data[i - 1] >> (CHUNK_SIZE - bit_shifts));
    }
    data_ptr->data[0] <<= bit_shifts;
  }
  data_ptr->cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator>>=(int n) {
  if (n < 0)
    throw std::invalid_argument("negative bits to shift");
  if (n == 0)
    return *this;
  ensureUnique();
  if (n >= data_ptr->bits_num) {
    reset();
    return *this;
  }
  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;
  if (chunk_shifts > 0) {
    for (int i = 0; i < data_ptr->chunk_num - chunk_shifts; i++) {
      data_ptr->data[i] = data_ptr->data[i + chunk_shifts];
    }
    for (int i = data_ptr->chunk_num - chunk_shifts; i < data_ptr->chunk_num;
         i++) {
      data_ptr->data[i] = 0;
    }
  }
  if (bit_shifts > 0) {
    for (int i = 0; i < data_ptr->chunk_num - 1; i++) {
      data_ptr->data[i] = (data_ptr->data[i] >> bit_shifts) |
                          (data_ptr->data[i + 1] << (CHUNK_SIZE - bit_shifts));
    }
    data_ptr->data[data_ptr->chunk_num - 1] >>= bit_shifts;
  }
  data_ptr->cleanUnusedBits();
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

BitArray::const_iterator::const_iterator(const BitArray *array, int index)
    : array(array), index(index) {}

bool BitArray::const_iterator::operator*() const {
  if (!array)
    throw std::logic_error("invalid iterator");
  return (*array)[index];
}

BitArray::const_iterator &BitArray::const_iterator::operator++() {
  ++index;
  return *this;
}

BitArray::const_iterator BitArray::const_iterator::operator++(int) {
  const_iterator tmp = *this;
  ++index;
  return tmp;
}

bool BitArray::const_iterator::operator==(const const_iterator &other) const {
  return array == other.array && index == other.index;
}

bool BitArray::const_iterator::operator!=(const const_iterator &other) const {
  return !(*this == other);
}

BitArray::const_iterator BitArray::begin() const {
  return const_iterator(this, 0);
}

BitArray::const_iterator BitArray::end() const {
  return const_iterator(this, size());
}

long BitArray::use_count() const { return data_ptr ? data_ptr.use_count() : 0; }

bool operator==(const BitArray &a, const BitArray &b) {
  if (a.size() != b.size())
    return false;
  if (!a.data_ptr || !b.data_ptr)
    return a.data_ptr.get() == b.data_ptr.get();
  int full_chunks = a.data_ptr->bits_num / BitArray::CHUNK_SIZE;
  for (int i = 0; i < full_chunks; i++) {
    if (a.data_ptr->data[i] != b.data_ptr->data[i]) {
      return false;
    }
  }
  int remaining_bits = a.data_ptr->bits_num % BitArray::CHUNK_SIZE;
  if (remaining_bits > 0) {
    Word mask = (1ULL << remaining_bits) - 1;
    if ((a.data_ptr->data[full_chunks] & mask) !=
        (b.data_ptr->data[full_chunks] & mask)) {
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