#pragma once
#include <cstdint>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>

using Word = uint32_t;

class BitArray {
private:
  struct BitArrayData {
    Word *data = nullptr;
    int bits_num = 0;
    int chunk_num = 0;
    static const int CHUNK_SIZE = sizeof(Word) * 8;

    BitArrayData() = default;

    BitArrayData(int num_bits, unsigned long value = 0) {
      if (num_bits < 0) {
        throw std::invalid_argument("invalid num_bits");
      }
      bits_num = num_bits;
      chunk_num = (num_bits + CHUNK_SIZE - 1) / CHUNK_SIZE;
      if (chunk_num > 0) {
        data = new Word[chunk_num];
        for (int i = 0; i < chunk_num; i++) {
          data[i] = 0;
        }
        if (num_bits > 0) {
          data[0] = static_cast<Word>(value);
          cleanUnusedBits();
        }
      }
    }

    BitArrayData(const BitArrayData& other) {
      bits_num = other.bits_num;
      chunk_num = other.chunk_num;
      if (chunk_num > 0) {
        data = new Word[chunk_num];
        for (int i = 0; i < chunk_num; i++) {
          data[i] = other.data[i];
        }
      }
    }

    ~BitArrayData() { delete[] data; }

    void cleanUnusedBits() {
      if (chunk_num > 0) {
        int used_bits_in_last_chunk = bits_num % CHUNK_SIZE;
        if (used_bits_in_last_chunk > 0) {
          Word mask = (1ULL << used_bits_in_last_chunk) - 1;
          data[chunk_num - 1] &= mask;
        }
      }
    }
  };

  void ensureUnique();

public:
  std::shared_ptr<BitArrayData> data_ptr;
  class const_iterator {
  private:
    const BitArray *array;
    int index;

  public:
    const_iterator(const BitArray *array = nullptr, int index = 0);
    bool operator*() const;
    const_iterator &operator++();
    const_iterator operator++(int);
    bool operator==(const const_iterator &other) const;
    bool operator!=(const const_iterator &other) const;
  };

  static const int CHUNK_SIZE;

  BitArray();
  explicit BitArray(int num_bits, unsigned long value = 0);
  BitArray(const BitArray &b);
  BitArray(BitArray &&x) noexcept;
  ~BitArray();

  void swap(BitArray &b) noexcept;
  BitArray &operator=(const BitArray &b);
  BitArray &operator=(BitArray &&x) noexcept;

  void resize(int num_bits, bool value = false);
  void clear();
  void push_back(bool bit);

  BitArray &operator&=(const BitArray &b);
  BitArray &operator|=(const BitArray &b);
  BitArray &operator^=(const BitArray &b);

  BitArray &operator<<=(int n);
  BitArray &operator>>=(int n);
  BitArray operator<<(int n) const;
  BitArray operator>>(int n) const;

  BitArray &set(int n, bool val = true);
  BitArray &set();
  BitArray &reset(int n);
  BitArray &reset();

  bool any() const;
  bool none() const;
  BitArray operator~() const;
  int count() const;

  bool operator[](int i) const;
  int size() const;
  bool empty() const;
  std::string to_string() const;

  const_iterator begin() const;
  const_iterator end() const;

  long use_count() const;
};

bool operator==(const BitArray &a, const BitArray &b);
bool operator!=(const BitArray &a, const BitArray &b);
BitArray operator&(const BitArray &b1, const BitArray &b2);
BitArray operator|(const BitArray &b1, const BitArray &b2);
BitArray operator^(const BitArray &b1, const BitArray &b2);