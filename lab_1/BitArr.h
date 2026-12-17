#pragma once

#include <string>
#include <vector>

class BitArray {
private:
    static constexpr int BITS_PER_WORD = sizeof(unsigned long) * 8;

    int num_bits_;
    std::vector<unsigned long> data_;

    static int words_for_bits(int n);
    static int word_index(int i);
    static int bit_shift(int i);
    unsigned long tail_mask() const;

    bool get(int i) const;
    void put(int i, bool val);

    void check_index(int i) const;
    void check_same_size(const BitArray& b) const;

    friend bool operator==(const BitArray& a, const BitArray& b);
public:
    class BitProxy {
        friend class BitArray;
        BitArray* array_;
        int index_;
        BitProxy(BitArray* array, int index);
    public:
        BitProxy(const BitProxy&) = default;
        operator bool() const;
        BitProxy& operator=(bool value);
        BitProxy& operator=(const BitProxy& other);
        BitProxy& flip();
    };

    class ConstIterator;

    class Iterator {
        friend class BitArray;
        friend class ConstIterator;
        BitArray* array_ = nullptr;
        int index_ = 0;
        Iterator(BitArray* array, int index) : array_(array), index_(index) {}
    public:

        Iterator() = default;
        BitProxy operator*() const;
        Iterator& operator++();
        Iterator operator++(int);
        friend bool operator==(const Iterator& a, const Iterator& b) {
            return a.array_ == b.array_ && a.index_ == b.index_;
        }
        friend bool operator!=(const Iterator& a, const Iterator& b) { return !(a == b); }
    };

    class ConstIterator {
        friend class BitArray;
        const BitArray* array_ = nullptr;
        int index_ = 0;
        ConstIterator(const BitArray* array, int index) : array_(array), index_(index) {}
    public:

        ConstIterator() = default;
        ConstIterator(const Iterator& it) : array_(it.array_), index_(it.index_) {}
        bool operator*() const;
        ConstIterator& operator++();
        ConstIterator operator++(int);
        friend bool operator==(const ConstIterator& a, const ConstIterator& b) {
            return a.array_ == b.array_ && a.index_ == b.index_;
        }
        friend bool operator!=(const ConstIterator& a, const ConstIterator& b) { return !(a == b); }
    };

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;
    ConstIterator cbegin() const;
    ConstIterator cend() const;

    BitArray();

    explicit BitArray(int num_bits, unsigned long value = 0);

    BitArray(const BitArray&) = default;

    void swap(BitArray& b);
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

    BitProxy operator[](int i);
    bool operator[](int i) const;

    int size() const;
    bool empty() const;

    std::string to_string() const;
};

bool operator==(const BitArray& a, const BitArray& b);
bool operator!=(const BitArray& a, const BitArray& b);

BitArray operator&(const BitArray& b1, const BitArray& b2);
BitArray operator|(const BitArray& b1, const BitArray& b2);
BitArray operator^(const BitArray& b1, const BitArray& b2);
