#include <cstdint>
#include <string>

using Word = uint32_t;

struct BitArrayData {
  Word *data;
  int bits_num;
  int chunk_num;
  int ref_count;
  BitArrayData(int bits = 0, int chunks = 0)
      : data(nullptr), bits_num(bits), chunk_num(chunks), ref_count(1) {
    if (chunks > 0) {
      data = new Word[chunks];
    }
  }
  ~BitArrayData() { delete[] data; }
};

class BitArray {
private:
public:
  static const int CHUNK_SIZE = sizeof(Word) * 8;
  BitArrayData *shared_data;

  // Make a private copy if shared
  void detach();

  // Clean unused bits in the last chunk
  void cleanUnusedBits();
  BitArray();
  explicit BitArray(int num_bits, unsigned long value = 0);
  BitArray(const BitArray &b);
  ~BitArray();

  void swap(BitArray &b);
  BitArray &operator=(const BitArray &b);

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

  // Const access - doesn't detach
  bool operator[](int i) const;
  // Non-const access - detaches if needed
  bool at(int i);

  int size() const;
  bool empty() const;
  std::string to_string() const;
};

bool operator==(const BitArray &a, const BitArray &b);
bool operator!=(const BitArray &a, const BitArray &b);
BitArray operator&(const BitArray &b1, const BitArray &b2);
BitArray operator|(const BitArray &b1, const BitArray &b2);
BitArray operator^(const BitArray &b1, const BitArray &b2);