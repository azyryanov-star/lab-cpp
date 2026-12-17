#include "BitArr.h"

#include <climits>
#include <cstddef>
#include <stdexcept>
#include <utility>

int BitArray::words_for_bits(int n) {
    return n / BITS_PER_WORD + (n % BITS_PER_WORD != 0);
}

int BitArray::word_index(int i) {
    return i / BITS_PER_WORD;
}

int BitArray::bit_shift(int i) {
    return BITS_PER_WORD - 1 - i % BITS_PER_WORD;
}

unsigned long BitArray::tail_mask() const {
    int used = num_bits_ % BITS_PER_WORD;
    if (used == 0) {
        return ~0UL;
    }
    return ~0UL << (BITS_PER_WORD - used);
}

bool BitArray::get(int i) const {
    return (data_[word_index(i)] >> bit_shift(i)) & 1UL;
}

void BitArray::put(int i, bool val) {
    unsigned long mask = 1UL << bit_shift(i);
    if (val) {
        data_[word_index(i)] |= mask;
    } else {
        data_[word_index(i)] &= ~mask;
    }
}

void BitArray::check_index(int i) const {
    if (i < 0 || i >= num_bits_) {
        throw std::out_of_range("BitArray: index out of range");
    }
}

void BitArray::check_same_size(const BitArray& b) const {
    if (num_bits_ != b.num_bits_) {
        throw std::invalid_argument("BitArray: sizes differ");
    }
}

BitArray::BitArray() : num_bits_(0) {}

BitArray::BitArray(int num_bits, unsigned long value) : num_bits_(0) {
    if (num_bits < 0) {
        throw std::invalid_argument("BitArray: negative size");
    }
    data_.assign(words_for_bits(num_bits), 0UL);
    num_bits_ = num_bits;
    for (int i = 0; i < num_bits_ && i < BITS_PER_WORD; ++i) {
        put(i, (value >> i) & 1UL);
    }
}

void BitArray::swap(BitArray& b) {
    std::swap(num_bits_, b.num_bits_);
    std::swap(data_, b.data_);
}

BitArray& BitArray::operator=(const BitArray& b) {
    BitArray tmp(b);
    swap(tmp);
    return *this;
}

void BitArray::resize(int num_bits, bool value) {
    if (num_bits < 0) {
        throw std::invalid_argument("BitArray: negative size");
    }
    int old_bits = num_bits_;
    data_.resize(words_for_bits(num_bits), 0UL);
    num_bits_ = num_bits;
    if (num_bits < old_bits) {
        if (num_bits_ > 0) {
            data_.back() &= tail_mask();
        }
        return;
    }
    if (value) {
        for (int i = old_bits; i < num_bits_; ++i) {
            put(i, true);
        }
    }
}

void BitArray::clear() {
    data_.clear();
    num_bits_ = 0;
}

void BitArray::push_back(bool bit) {
    if (num_bits_ == INT_MAX) {
        throw std::length_error("BitArray: too many bits");
    }
    resize(num_bits_ + 1, bit);
}

BitArray& BitArray::operator&=(const BitArray& b) {
    check_same_size(b);
    for (std::size_t i = 0; i < data_.size(); ++i) {
        data_[i] &= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b) {
    check_same_size(b);
    for (std::size_t i = 0; i < data_.size(); ++i) {
        data_[i] |= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b) {
    check_same_size(b);
    for (std::size_t i = 0; i < data_.size(); ++i) {
        data_[i] ^= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator<<=(int n) {
    if (n < 0) {
        throw std::invalid_argument("BitArray: negative shift");
    }
    for (int i = 0; i < num_bits_; ++i) {
        const bool shiftedBit = n < num_bits_ - i && get(i + n);
        put(i, shiftedBit);
    }
    return *this;
}

BitArray& BitArray::operator>>=(int n) {
    if (n < 0) {
        throw std::invalid_argument("BitArray: negative shift");
    }
    for (int i = num_bits_ - 1; i >= 0; --i) {
        const bool shiftedBit = n <= i && get(i - n);
        put(i, shiftedBit);
    }
    return *this;
}

BitArray BitArray::operator<<(int n) const {
    BitArray res(*this);
    res <<= n;
    return res;
}

BitArray BitArray::operator>>(int n) const {
    BitArray res(*this);
    res >>= n;
    return res;
}

BitArray& BitArray::set(int n, bool val) {
    check_index(n);
    put(n, val);
    return *this;
}

BitArray& BitArray::set() {
    for (unsigned long& w : data_) {
        w = ~0UL;
    }
    if (num_bits_ > 0) {
        data_.back() &= tail_mask();
    }
    return *this;
}

BitArray& BitArray::reset(int n) {
    check_index(n);
    put(n, false);
    return *this;
}

BitArray& BitArray::reset() {
    for (unsigned long& w : data_) {
        w = 0UL;
    }
    return *this;
}

bool BitArray::any() const {
    for (unsigned long w : data_) {
        if (w != 0UL) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const {
    return !any();
}

BitArray BitArray::operator~() const {
    BitArray res(*this);
    for (unsigned long& w : res.data_) {
        w = ~w;
    }
    if (res.num_bits_ > 0) {
        res.data_.back() &= res.tail_mask();
    }
    return res;
}

int BitArray::count() const {
    int setBits = 0;
    for (unsigned long w : data_) {
        for (; w != 0; w &= w - 1) {
            ++setBits;  
        }
    }
    return setBits;
}

bool BitArray::operator[](int i) const {
    check_index(i);
    return get(i);
}

int BitArray::size() const {
    return num_bits_;
}

bool BitArray::empty() const {
    return num_bits_ == 0;
}

std::string BitArray::to_string() const {
    std::string s;
    s.reserve(num_bits_);
    for (auto bit : *this) {
        s += bit ? '1' : '0';
    }
    return s;
}

bool operator==(const BitArray& a, const BitArray& b) {
    return a.num_bits_ == b.num_bits_ && a.data_ == b.data_;
}

bool operator!=(const BitArray& a, const BitArray& b) {
    return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2) {
    BitArray res(b1);
    res &= b2;
    return res;
}

BitArray operator|(const BitArray& b1, const BitArray& b2) {
    BitArray res(b1);
    res |= b2;
    return res;
}

BitArray operator^(const BitArray& b1, const BitArray& b2) {
    BitArray res(b1);
    res ^= b2;
    return res;
}

BitArray::BitProxy::BitProxy(BitArray* array, int index) : array_(array), index_(index) {}

BitArray::BitProxy::operator bool() const {
    return array_->get(index_);
}

BitArray::BitProxy& BitArray::BitProxy::operator=(bool value) {
    array_->put(index_, value);
    return *this;
}   

BitArray::BitProxy& BitArray::BitProxy::operator=(const BitProxy& other) {
    return *this = static_cast<bool>(other);
}

BitArray::BitProxy& BitArray::BitProxy::flip() {
    return *this = !static_cast<bool>(*this);
}

BitArray::BitProxy BitArray::operator[](int i) {
    check_index(i);
    return BitProxy(this, i);
}

BitArray::Iterator BitArray::begin() {
    return Iterator(this, 0);
}

BitArray::Iterator BitArray::end() {
    return Iterator(this, num_bits_);
}

BitArray::ConstIterator BitArray::cbegin() const {
    return ConstIterator(this, 0);
}

BitArray::ConstIterator BitArray::cend() const {
    return ConstIterator(this, num_bits_);
}

BitArray::ConstIterator BitArray::begin() const {
    return cbegin();
}

BitArray::ConstIterator BitArray::end() const {
    return cend();
}

BitArray::BitProxy BitArray::Iterator::operator*() const {
    return (*array_)[index_];
}

BitArray::Iterator& BitArray::Iterator::operator++() {
    ++index_;
    return *this;
}

BitArray::Iterator BitArray::Iterator::operator++(int) {
    Iterator previous = *this;
    ++*this;
    return previous;
}

bool BitArray::ConstIterator::operator*() const {
    return (*array_)[index_];
}

BitArray::ConstIterator& BitArray::ConstIterator::operator++() {
    ++index_;
    return *this;
}

BitArray::ConstIterator BitArray::ConstIterator::operator++(int) {
    ConstIterator previous = *this;
    ++*this;
    return previous;
}
