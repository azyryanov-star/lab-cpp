#include "../BitArr.h"

#include <gtest/gtest.h>
#include <climits>
#include <stdexcept>

TEST(BitArrayTest, ConstructionAndCopy) {
    EXPECT_TRUE(BitArray().empty());
    EXPECT_THROW(BitArray(-1), std::invalid_argument);
    BitArray a(70, 5);
    EXPECT_EQ(a.to_string(), "101" + std::string(67, '0'));
    BitArray b(a), c;
    c = a;
    b.reset(0);
    EXPECT_TRUE(a[0]);
    EXPECT_EQ(c, a);
    c = c;
    EXPECT_EQ(c, a);
    a.swap(b);
    EXPECT_FALSE(a[0]);
    EXPECT_TRUE(b[0]);
    EXPECT_NE(a, b);
}

TEST(BitArrayTest, ResizeAndAppend) {
    BitArray a(3, 7);
    a.resize(70, true);
    EXPECT_EQ(a.count(), 70);
    a.resize(2);
    a.resize(5);
    EXPECT_EQ(a.to_string(), "11000");
    EXPECT_THROW(a.resize(-1), std::invalid_argument);
    a.resize(0);
    EXPECT_TRUE(a.empty());
    for (int i = 0; i < 130; ++i) {
        a.push_back(i % 3 == 0);
    }
    EXPECT_EQ(a.size(), 130);
    EXPECT_EQ(a.count(), 44);
    EXPECT_TRUE(a[129]);
    a.clear();
    EXPECT_TRUE(a.empty());
}

TEST(BitArrayTest, AppendLimit) {
    BitArray a(INT_MAX);
    EXPECT_THROW(a.push_back(true), std::length_error);
}

TEST(BitArrayTest, Bitwise) {
    BitArray a(4, 3), b(4, 5), different(5);
    EXPECT_EQ((a & b).to_string(), "1000");
    EXPECT_EQ((a | b).to_string(), "1110");
    EXPECT_EQ((a ^ b).to_string(), "0110");
    EXPECT_EQ((~a).to_string(), "0011");
    EXPECT_EQ(a.to_string(), "1100");
    EXPECT_THROW(a & different, std::invalid_argument);
    EXPECT_THROW(a | different, std::invalid_argument);
    EXPECT_THROW(a ^ different, std::invalid_argument);
}

TEST(BitArrayTest, Shifts) {
    BitArray a(6, 0b101101);
    EXPECT_EQ((a << 2).to_string(), "110100");
    EXPECT_EQ((a >> 2).to_string(), "001011");
    EXPECT_EQ(a.to_string(), "101101");
    EXPECT_THROW(a << -1, std::invalid_argument);
    EXPECT_THROW(a >> -1, std::invalid_argument);
    BitArray wide(132);
    wide.set(131);
    wide <<= 130;
    EXPECT_TRUE(wide[1]);
    wide >>= 130;
    EXPECT_TRUE(wide[131]);
    EXPECT_EQ(wide.count(), 1);
    EXPECT_TRUE((wide << wide.size()).none());
}

TEST(BitArrayTest, SetResetAndQueries) {
    BitArray a(70);
    EXPECT_TRUE(a.none());
    a.set(65);
    EXPECT_TRUE(a.any());
    EXPECT_TRUE(a[65]);
    a.reset(65);
    EXPECT_TRUE(a.none());
    EXPECT_EQ(a.set().count(), 70);
    EXPECT_EQ(a.reset().count(), 0);
    EXPECT_EQ(a.size(), 70);
    EXPECT_THROW(a.set(-1), std::out_of_range);
    EXPECT_THROW(a.reset(a.size()), std::out_of_range);
    EXPECT_EQ(BitArray(64).set().count(), 64);
    EXPECT_TRUE((~BitArray()).empty());
}

TEST(BitArrayTest, IndexAndProxy) {
    BitArray a(3, 1);
    const BitArray& read = a;
    a[1] = a[0];
    a[2] = true;
    a[0].flip();
    EXPECT_EQ(a.to_string(), "011");
    EXPECT_FALSE(read[0]);
    EXPECT_THROW(a[-1], std::out_of_range);
    EXPECT_THROW(read[3], std::out_of_range);
}

TEST(BitArrayTest, Iterators) {
    BitArray a(3);
    auto it = a.begin();
    *it++ = true;
    EXPECT_FALSE(*it);
    auto& next = ++it;
    EXPECT_EQ(&next, &it);
    *it = true;
    EXPECT_EQ(++it, a.end());
    const BitArray& read = a;
    BitArray::ConstIterator pos = a.begin();
    EXPECT_EQ(pos, read.begin());
    EXPECT_TRUE(*pos++);
    EXPECT_FALSE(*pos);
    EXPECT_TRUE(*++pos);
    EXPECT_EQ(++pos, read.end());
    EXPECT_EQ(read.cbegin(), read.begin());
    EXPECT_EQ(read.cend(), read.end());
    EXPECT_NE(a.begin(), a.end());
    EXPECT_NE(read.begin(), read.end());
}

TEST(BitArrayTest, RangeBasedFor) {
    BitArray bits(5);
    bits.set(0).set(2).set(3);

    std::string values;
    for (auto bit : bits) {
        values += bit ? '1' : '0';
    }
    EXPECT_EQ(values, "10110");

    values.clear();
    const BitArray& read = bits;
    for (auto bit : read) {
        values += bit ? '1' : '0';
    }
    EXPECT_EQ(values, "10110");

    const BitArray empty;
    int count = 0;
    for ([[maybe_unused]] auto bit : empty) {
        ++count;
    }
    EXPECT_EQ(count, 0);
}

TEST(BitArrayTest, IteratesOverOneMillionBits) {
    const int size = 1'000'003;
    BitArray bits(size);
    auto it = bits.begin();
    for (int i = 0; i < size; ++i, ++it) {
        ASSERT_NE(it, bits.end());
        *it = (i % 3 == 0);
    }
    EXPECT_EQ(it, bits.end());

    auto pos = bits.cbegin();
    for (int i = 0; i < size; ++i, ++pos) {
        ASSERT_NE(pos, bits.cend());
        ASSERT_EQ(*pos, i % 3 == 0) << i;
        ASSERT_EQ(static_cast<bool>(bits[i]), i % 3 == 0) << i;
    }
    EXPECT_EQ(pos, bits.cend());
}

TEST(BitArrayTest, IteratorDereferenceOutsideArrayThrows) {
    BitArray bits(50);
    auto it = bits.begin();
    auto pos = bits.cbegin();
    for (int i = 0; i < 100; ++i, ++it, ++pos) {
        if (i == 49) {
            EXPECT_NO_THROW(*it = true);
            EXPECT_TRUE(*pos);
        }
        if (i == 50) {
            EXPECT_EQ(it, bits.end());
            EXPECT_EQ(pos, bits.cend());
            EXPECT_THROW((void)*it, std::out_of_range);
            EXPECT_THROW((void)*pos, std::out_of_range);
        }
    }
    EXPECT_THROW(*it = true, std::out_of_range);
    EXPECT_THROW((void)*pos, std::out_of_range);
}
