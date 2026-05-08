#pragma once

#ifdef _MSC_VER
#include <intrin.h>
#endif
#include <cstdint>
#include <cstring>

// function to return the index of a 64-bit unsigned integer's least significant bit
inline std::uint8_t lsbIndex(std::uint64_t x)
{
    if (!x) return 64;
#if defined(_MSC_VER) // visual studio version
    unsigned long index;
    _BitScanForward64(&index, x);
    return index;
#endif
}

// function to return the index of a 64-bit unsigned integer's most significant bit
inline std::uint8_t msbIndex(std::uint64_t x)
{
    if (!x) return 64;
#if defined(_MSC_VER) // visual studio version
    unsigned long index;
    _BitScanReverse64(&index, x);
#endif
}
