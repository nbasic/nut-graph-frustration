#pragma once
#include <cstdint>

#ifdef MODE_64BIT
using word_t = std::uint64_t;
constexpr std::size_t N_MAX = 64;
constexpr std::size_t M_MAX = 2016;
constexpr std::size_t BUFFER_SIZE = 32768;

inline unsigned popcount(word_t x) noexcept {
    return __builtin_popcountll(x);
}

#else
using word_t = std::uint32_t;
constexpr std::size_t N_MAX = 32;
constexpr std::size_t M_MAX = 496;
constexpr std::size_t BUFFER_SIZE = 4096;

inline unsigned popcount(word_t x) noexcept {
    return __builtin_popcount(x);
}

#endif
