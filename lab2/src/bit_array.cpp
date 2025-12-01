#include "bit_array.h"
#include <cstring>
#include <stdexcept>

// Private helper: detach if shared
void BitArray::detach() {
  if (shared_data->ref_count > 1) {
    // Decrease ref count for old data
    shared_data->ref_count--;

    // Create new data with ref_count = 1
    BitArrayData *new_data =
        new BitArrayData(shared_data->bits_num, shared_data->chunk_num);

    // Copy the bits
    for (int i = 0; i < shared_data->chunk_num; i++) {
      new_data->data[i] = shared_data->data[i];
    }

    // Point to new data
    shared_data = new_data;
  }
}

void BitArray::cleanUnusedBits() {
  if (shared_data->chunk_num > 0) {
    int used_bits_in_last_chunk = shared_data->bits_num % CHUNK_SIZE;
    if (used_bits_in_last_chunk > 0) {
      Word mask = (1ULL << used_bits_in_last_chunk) - 1;
      shared_data->data[shared_data->chunk_num - 1] &= mask;
    }
  }
}

// Default constructor
BitArray::BitArray() { shared_data = new BitArrayData(0, 0); }

// Constructor with size and initial value
BitArray::BitArray(int num_bits, unsigned long value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }

  int chunk_num = (num_bits + CHUNK_SIZE - 1) / CHUNK_SIZE;
  shared_data = new BitArrayData(num_bits, chunk_num);

  // Initialize data
  for (int i = 0; i < chunk_num; i++) {
    shared_data->data[i] = 0;
  }

  if (chunk_num > 0) {
    shared_data->data[0] = static_cast<Word>(value);
    cleanUnusedBits();
  }
}

// Copy constructor (shallow copy)
BitArray::BitArray(const BitArray &b) {
  shared_data = b.shared_data;
  shared_data->ref_count++;
}

// Destructor
BitArray::~BitArray() {
  if (--shared_data->ref_count == 0) {
    delete shared_data;
  }
}

void BitArray::swap(BitArray &b) { std::swap(shared_data, b.shared_data); }

BitArray &BitArray::operator=(const BitArray &b) {
  if (this != &b) {
    // Decrease ref count for current data
    if (--shared_data->ref_count == 0) {
      delete shared_data;
    }

    // Share the data from b
    shared_data = b.shared_data;
    shared_data->ref_count++;
  }
  return *this;
}

void BitArray::resize(int num_bits, bool value) {
  if (num_bits < 0) {
    throw std::invalid_argument("invalid num_bits");
  }

  if (num_bits == shared_data->bits_num) {
    return;
  }

  // Detach if shared before modifying
  detach();

  int new_chunk_num = (num_bits + CHUNK_SIZE - 1) / CHUNK_SIZE;

  if (num_bits < shared_data->bits_num) {
    // Shrinking
    shared_data->bits_num = num_bits;
    shared_data->chunk_num = new_chunk_num;
    cleanUnusedBits();
    return;
  }

  if (new_chunk_num > shared_data->chunk_num) {
    // Need to allocate more memory
    Word *new_data = new Word[new_chunk_num];

    // Copy existing data
    for (int i = 0; i < shared_data->chunk_num; i++) {
      new_data[i] = shared_data->data[i];
    }

    // Fill new chunks
    Word fill_value = value ? ~0U : 0U;
    for (int i = shared_data->chunk_num; i < new_chunk_num; i++) {
      new_data[i] = fill_value;
    }

    // If extending with 1s, we need to set the unused bits in the old last
    // chunk
    if (value && shared_data->chunk_num > 0) {
      int unused_bits_in_old_last =
          CHUNK_SIZE - (shared_data->bits_num % CHUNK_SIZE);
      if (unused_bits_in_old_last != CHUNK_SIZE) {
        Word mask = (~0U) << (shared_data->bits_num % CHUNK_SIZE);
        new_data[shared_data->chunk_num - 1] |= mask;
      }
    }

    // Replace old data
    delete[] shared_data->data;
    shared_data->data = new_data;
    shared_data->chunk_num = new_chunk_num;
  } else {
    // Same chunk count, just extending within the last chunk
    int old_bits_in_last = shared_data->bits_num % CHUNK_SIZE;
    int new_bits_in_last = num_bits % CHUNK_SIZE;
    if (new_bits_in_last == 0 && num_bits > 0) {
      new_bits_in_last = CHUNK_SIZE;
    }

    if (old_bits_in_last < new_bits_in_last) {
      Word mask;
      if (value) {
        mask = ((1ULL << (new_bits_in_last - old_bits_in_last)) - 1)
               << old_bits_in_last;
        shared_data->data[shared_data->chunk_num - 1] |= mask;
      } else {
        mask = ((1ULL << (new_bits_in_last - old_bits_in_last)) - 1)
               << old_bits_in_last;
        shared_data->data[shared_data->chunk_num - 1] &= ~mask;
      }
    }
  }

  shared_data->bits_num = num_bits;
  cleanUnusedBits();
}

void BitArray::clear() {
  // Detach if shared
  detach();

  delete[] shared_data->data;
  shared_data->data = nullptr;
  shared_data->bits_num = 0;
  shared_data->chunk_num = 0;
}

void BitArray::push_back(bool bit) {
  resize(shared_data->bits_num + 1);
  set(shared_data->bits_num - 1, bit);
}

BitArray &BitArray::operator&=(const BitArray &b) {
  if (shared_data->bits_num != b.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }

  // Detach if shared
  detach();

  for (int i = 0; i < shared_data->chunk_num; i++) {
    shared_data->data[i] &= b.shared_data->data[i];
  }

  cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator|=(const BitArray &b) {
  if (shared_data->bits_num != b.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }

  // Detach if shared
  detach();

  for (int i = 0; i < shared_data->chunk_num; i++) {
    shared_data->data[i] |= b.shared_data->data[i];
  }

  cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator^=(const BitArray &b) {
  if (shared_data->bits_num != b.size()) {
    throw std::invalid_argument("arrays' size mismatch");
  }

  // Detach if shared
  detach();

  for (int i = 0; i < shared_data->chunk_num; i++) {
    shared_data->data[i] ^= b.shared_data->data[i];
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
  if (n < 0 || n >= shared_data->bits_num) {
    throw std::out_of_range("invalid bit access");
  }

  // Detach if shared
  detach();

  int chunk_index = n / CHUNK_SIZE;
  int bit_index = n % CHUNK_SIZE;

  if (val) {
    shared_data->data[chunk_index] |= 1U << bit_index;
  } else {
    shared_data->data[chunk_index] &= ~(1U << bit_index);
  }

  return *this;
}

BitArray &BitArray::set() {
  // Detach if shared
  detach();

  for (int i = 0; i < shared_data->chunk_num; ++i) {
    shared_data->data[i] = ~0U;
  }

  if (shared_data->chunk_num > 0) {
    int unused_bits = CHUNK_SIZE - (shared_data->bits_num % CHUNK_SIZE);
    if (unused_bits != CHUNK_SIZE) {
      shared_data->data[shared_data->chunk_num - 1] &= ~0U >> unused_bits;
    }
  }

  return *this;
}

BitArray &BitArray::reset(int n) {
  if (n < 0 || n >= shared_data->bits_num) {
    throw std::out_of_range("invalid bit access");
  }

  // Detach if shared
  detach();

  int chunk_index = n / CHUNK_SIZE;
  int bit_index = n % CHUNK_SIZE;
  shared_data->data[chunk_index] &= ~(1U << bit_index);

  return *this;
}

BitArray &BitArray::reset() {
  // Detach if shared
  detach();

  for (int i = 0; i < shared_data->chunk_num; i++) {
    shared_data->data[i] = 0;
  }

  return *this;
}

bool BitArray::any() const {
  if (shared_data->chunk_num == 0) {
    return false;
  }

  for (int i = 0; i < shared_data->chunk_num - 1; i++) {
    if (shared_data->data[i] != 0) {
      return true;
    }
  }

  int used_bits_in_last_chunk = shared_data->bits_num % CHUNK_SIZE;
  if (used_bits_in_last_chunk == 0) {
    return shared_data->data[shared_data->chunk_num - 1] != 0;
  } else {
    Word mask = (1ULL << used_bits_in_last_chunk) - 1;
    return (shared_data->data[shared_data->chunk_num - 1] & mask) != 0;
  }
}

bool BitArray::none() const { return !any(); }

BitArray BitArray::operator~() const {
  BitArray result(*this);

  // Detach in the result (since we're modifying it)
  result.detach();

  for (int i = 0; i < result.shared_data->chunk_num; i++) {
    result.shared_data->data[i] = ~result.shared_data->data[i];
  }

  result.cleanUnusedBits();
  return result;
}

int BitArray::count() const {
  int total_count = 0;

  for (int i = 0; i < shared_data->chunk_num - 1; i++) {
    Word chunk = shared_data->data[i];
    while (chunk) {
      total_count++;
      chunk &= chunk - 1;
    }
  }

  if (shared_data->chunk_num > 0) {
    Word last_chunk = shared_data->data[shared_data->chunk_num - 1];
    int used_bits_in_last_chunk = shared_data->bits_num % CHUNK_SIZE;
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

// Const accessor - doesn't detach
bool BitArray::operator[](int i) const {
  if (i < 0 || i >= shared_data->bits_num) {
    throw std::out_of_range("invalid bit access");
  }

  return (shared_data->data[i / CHUNK_SIZE] >> (i % CHUNK_SIZE)) & 1U;
}

// Non-const accessor - detaches if needed
bool BitArray::at(int i) {
  if (i < 0 || i >= shared_data->bits_num) {
    throw std::out_of_range("invalid bit access");
  }

  // Detach if shared (because caller might modify the bit)
  detach();

  return (shared_data->data[i / CHUNK_SIZE] >> (i % CHUNK_SIZE)) & 1U;
}

int BitArray::size() const { return shared_data->bits_num; }

bool BitArray::empty() const { return shared_data->bits_num == 0; }

std::string BitArray::to_string() const {
  std::string result;
  result.reserve(shared_data->bits_num);

  if (shared_data->bits_num == 0) {
    return result;
  }

  for (int chunk_index = shared_data->chunk_num - 1; chunk_index >= 0;
       chunk_index--) {
    Word current_chunk = shared_data->data[chunk_index];
    int start_bit, end_bit;

    if (chunk_index == shared_data->chunk_num - 1) {
      int used_bits = shared_data->bits_num % CHUNK_SIZE;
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

BitArray &BitArray::operator<<=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }

  if (n == 0) {
    return *this;
  }

  // Detach if shared
  detach();

  if (n >= shared_data->bits_num) {
    reset();
    return *this;
  }

  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;

  if (chunk_shifts > 0) {
    for (int i = shared_data->chunk_num - 1; i >= chunk_shifts; i--) {
      shared_data->data[i] = shared_data->data[i - chunk_shifts];
    }
    for (int i = 0; i < chunk_shifts && i < shared_data->chunk_num; i++) {
      shared_data->data[i] = 0;
    }
  }

  if (bit_shifts > 0) {
    for (int i = shared_data->chunk_num - 1; i > 0; i--) {
      shared_data->data[i] =
          (shared_data->data[i] << bit_shifts) |
          (shared_data->data[i - 1] >> (CHUNK_SIZE - bit_shifts));
    }
    shared_data->data[0] <<= bit_shifts;
  }

  cleanUnusedBits();
  return *this;
}

BitArray &BitArray::operator>>=(int n) {
  if (n < 0) {
    throw std::invalid_argument("negative bits to shift");
  }

  if (n == 0) {
    return *this;
  }

  // Detach if shared
  detach();

  if (n >= shared_data->bits_num) {
    reset();
    return *this;
  }

  int chunk_shifts = n / CHUNK_SIZE;
  int bit_shifts = n % CHUNK_SIZE;

  if (chunk_shifts > 0) {
    for (int i = 0; i < shared_data->chunk_num - chunk_shifts; i++) {
      shared_data->data[i] = shared_data->data[i + chunk_shifts];
    }
    for (int i = shared_data->chunk_num - chunk_shifts;
         i < shared_data->chunk_num; i++) {
      shared_data->data[i] = 0;
    }
  }

  if (bit_shifts > 0) {
    for (int i = 0; i < shared_data->chunk_num - 1; i++) {
      shared_data->data[i] =
          (shared_data->data[i] >> bit_shifts) |
          (shared_data->data[i + 1] << (CHUNK_SIZE - bit_shifts));
    }
    shared_data->data[shared_data->chunk_num - 1] >>= bit_shifts;
  }

  cleanUnusedBits();
  return *this;
}

bool operator==(const BitArray &a, const BitArray &b) {
  if (a.size() != b.size()) {
    return false;
  }

  int full_chunks = a.size() / a.CHUNK_SIZE;
  for (int i = 0; i < full_chunks; i++) {
    if (a.shared_data->data[i] != b.shared_data->data[i]) {
      return false;
    }
  }

  int remaining_bits = a.size() % a.CHUNK_SIZE;
  if (remaining_bits > 0) {
    Word mask = (1ULL << remaining_bits) - 1;
    if ((a.shared_data->data[full_chunks] & mask) !=
        (b.shared_data->data[full_chunks] & mask)) {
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