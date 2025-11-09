#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <bitset>
#include <cstdint>
#include "bit_array.h"

class BitArray {
public:
    BitArray();
    ~BitArray();

    explicit BitArray(int num_bits, unsigned long value = 0);
    BitArray(const BitArray& b);

    void swap(BitArray& b) noexcept;

    BitArray& operator=(const BitArray& b);

    void resize(int num_bits, bool value = false);

    void clear();

    void push_back(bool bit);

    BitArray& operator&=(const BitArray& b);
    BitArray& operator|=(const BitArray& b);
    BitArray& operator^=(const BitArray& b);

    BitArray& operator<<=(int n);
    BitArray& operator>>=(int n);
    BitArray operator<<(int n) const;
    BitArray operator>>(int n) const;

    BitArray& set(int n, bool val = true);
    BitArray& set();

    BitArray& reset(int n);
    BitArray& reset();

    bool any() const;
    bool none() const;

    BitArray operator~() const;

    int count() const;

    bool operator[](int i) const;

    int size() const;
    bool empty() const;

    std::string to_string() const;

private:
    static const int kWordBits = 64;
    using word_t = uint64_t;

    int size_;
    std::vector<word_t> data_;

    void check_index(int i) const;
    void same_size_or_throw(const BitArray& b) const;
    void trim();
    int num_words_needed(int num_bits) const;
};

BitArray::BitArray() : size_(0), data_() {}

BitArray::~BitArray() = default;

BitArray::BitArray(int num_bits, unsigned long value) : size_(0) {
    if (num_bits < 0) {
        throw std::invalid_argument("Negative size");
    }
    size_ = num_bits;
    int num_words = num_words_needed(num_bits);
    data_.resize(num_words, 0);

    if (num_bits == 0) {
        return;
    }

    int bits_to_set = std::min(num_bits, static_cast<int>(sizeof(unsigned long) * 8));
    for (int i = 0; i < bits_to_set; ++i) {
        if (value & (1UL << i)) {
            this->set(i, true);
        }
    }
}

BitArray::BitArray(const BitArray& b) : size_(b.size_), data_(b.data_) {}

void BitArray::swap(BitArray& b) noexcept {
    using std::swap;
    swap(size_, b.size_);
    swap(data_, b.data_);
}

BitArray& BitArray::operator=(const BitArray& b) {
    if (this != &b) {
        size_ = b.size_;
        data_ = b.data_;
    }
    return *this;
}

void BitArray::resize(int num_bits, bool value) {
    if (num_bits < 0) {
        throw std::invalid_argument("Negative size");
    }
    if (num_bits == size_) {
        return;
    }

    int old_size = size_;
    size_ = num_bits;
    int new_num_words = num_words_needed(num_bits);
    data_.resize(new_num_words, 0);

    if (num_bits > old_size) {
        if (value) {
            for (int i = old_size; i < num_bits; ++i) {
                set(i, true);
            }
        }
    }

    if (new_num_words > 0) {
        trim();
    } else {
        data_.clear();
    }
}

void BitArray::clear() {
    size_ = 0;
    data_.clear();
}

void BitArray::push_back(bool bit) {
    int new_size = size_ + 1;
    int new_num_words = num_words_needed(new_size);
    if (new_num_words > static_cast<int>(data_.size())) {
        data_.resize(new_num_words, 0);
    }
    size_ = new_size;
    set(size_ - 1, bit);
}

BitArray& BitArray::operator&=(const BitArray& b) {
    same_size_or_throw(b);
    for (size_t i = 0; i < data_.size(); ++i) {
        data_[i] &= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b) {
    same_size_or_throw(b);
    for (size_t i = 0; i < data_.size(); ++i) {
        data_[i] |= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b) {
    same_size_or_throw(b);
    for (size_t i = 0; i < data_.size(); ++i) {
        data_[i] ^= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator<<=(int n) {
    if (n < 0) {
        throw std::invalid_argument("Negative shift count");
    }
    if (n >= size_) {
        reset();
        return *this;
    }
    if (n == 0) {
        return *this;
    }

    int num_words = num_words_needed(size_);
    int word_shift = n / kWordBits;
    int bit_shift = n % kWordBits;

    if (word_shift >= num_words) {
        reset();
        return *this;
    }

    for (int i = 0; i < word_shift; ++i) {
        data_[i] = 0;
    }

    for (int i = num_words - 1; i >= word_shift; --i) {
        word_t current = data_[i - word_shift] << bit_shift;
        if (bit_shift != 0 && (i - word_shift - 1) >= 0) {
            current |= (data_[i - word_shift - 1] >> (kWordBits - bit_shift));
        }
        data_[i] = current;
    }

    trim();
    return *this;
}

BitArray& BitArray::operator>>=(int n) {
    if (n < 0) {
        throw std::invalid_argument("Negative shift count");
    }
    if (n >= size_) {
        reset();
        return *this;
    }
    if (n == 0) {
        return *this;
    }

    int num_words = num_words_needed(size_);
    int word_shift = n / kWordBits;
    int bit_shift = n % kWordBits;

    if (word_shift >= num_words) {
        reset();
        return *this;
    }

    for (int i = num_words - 1; i >= num_words - word_shift; --i) {
        data_[i] = 0;
    }

    for (int i = 0; i < num_words - word_shift; ++i) {
        word_t current = data_[i + word_shift] >> bit_shift;
        if (bit_shift != 0 && (i + word_shift + 1) < num_words) {
            current |= (data_[i + word_shift + 1] << (kWordBits - bit_shift));
        }
        data_[i] = current;
    }

    trim();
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

BitArray& BitArray::set(int n, bool val) {
    check_index(n);
    int word_idx = n / kWordBits;
    int bit_idx = n % kWordBits;
    word_t mask = static_cast<word_t>(1) << bit_idx;
    if (val) {
        data_[word_idx] |= mask;
    } else {
        data_[word_idx] &= ~mask;
    }
    return *this;
}

BitArray& BitArray::set() {
    for (size_t i = 0; i < data_.size(); ++i) {
        data_[i] = ~static_cast<word_t>(0);
    }
    trim();
    return *this;
}

BitArray& BitArray::reset(int n) {
    return set(n, false);
}

BitArray& BitArray::reset() {
    for (size_t i = 0; i < data_.size(); ++i) {
        data_[i] = 0;
    }
    return *this;
}

bool BitArray::any() const {
    for (word_t w : data_) {
        if (w != 0) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const {
    return !any();
}

BitArray BitArray::operator~() const {
    BitArray result(*this);
    for (size_t i = 0; i < result.data_.size(); ++i) {
        result.data_[i] = ~result.data_[i];
    }
    result.trim();
    return result;
}

int BitArray::count() const {
    int cnt = 0;
    for (word_t w : data_) {
        cnt += std::bitset<64>(w).count();
    }
    return cnt;
}

bool BitArray::operator[](int i) const {
    check_index(i);
    int word_idx = i / kWordBits;
    int bit_idx = i % kWordBits;
    return (data_[word_idx] >> bit_idx) & 1;
}

int BitArray::size() const {
    return size_;
}

bool BitArray::empty() const {
    return size_ == 0;
}

std::string BitArray::to_string() const {
    if (size_ == 0) {
        return "";
    }
    std::string s(size_, '0');
    for (int i = 0; i < size_; ++i) {
        int word_idx = i / kWordBits;
        int bit_idx = i % kWordBits;
        if (data_[word_idx] & (static_cast<word_t>(1) << bit_idx)) {
            s[size_ - 1 - i] = '1';
        }
    }
    return s;
}

void BitArray::check_index(int i) const {
    if (i < 0 || i >= size_) {
        throw std::out_of_range("Bit index out of range");
    }
}

void BitArray::same_size_or_throw(const BitArray& b) const {
    if (size_ != b.size_) {
        throw std::invalid_argument("BitArray sizes do not match");
    }
}

void BitArray::trim() {
    if (size_ == 0) {
        return;
    }
    int last_word_idx = (size_ - 1) / kWordBits;
    int bits_in_last_word = (size_ - 1) % kWordBits + 1;
    if (bits_in_last_word == kWordBits) {
        return;
    }
    word_t mask = (static_cast<word_t>(1) << bits_in_last_word) - 1;
    data_[last_word_idx] &= mask;
}

int BitArray::num_words_needed(int num_bits) const {
    if (num_bits <= 0) {
        return 0;
    }
    return (num_bits + kWordBits - 1) / kWordBits;
}

bool operator==(const BitArray& a, const BitArray& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.data_.size(); ++i) {
        if (a.data_[i] != b.data_[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const BitArray& a, const BitArray& b) {
    return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result &= b2;
    return result;
}

BitArray operator|(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result |= b2;
    return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2) {
    BitArray result(b1);
    result ^= b2;
    return result;
}
