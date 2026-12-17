#pragma once

#include <cstddef>
#include <ostream>
#include <tuple>

template <std::size_t Index = 0, class Char, class Traits, class... Types>
std::basic_ostream<Char, Traits>& operator<<(std::basic_ostream<Char, Traits>& out,
                                            const std::tuple<Types...>& values) {
    if constexpr (Index == 0) {
        out << '(';
    }
    if constexpr (Index < sizeof...(Types)) {
        if constexpr (Index > 0) {
            out << ", ";
        }
        out << std::get<Index>(values);
        return operator<< <Index + 1>(out, values);
    }
    return out << ')';
}
