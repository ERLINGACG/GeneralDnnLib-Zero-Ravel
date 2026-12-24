//
// Created by HP on 2026/12/24.
//

#ifndef REVAL_RAVEL_UNIT_MEMORY_UTILS_H
#define REVAL_RAVEL_UNIT_MEMORY_UTILS_H
#include <cstdint>
namespace ravel::unit::memory {
    enum class MemoryUnit : uint8_t { bit, byte, kib, mib, gib };
}
namespace ravel::unit::memory
{
    //   bit=2^0, byte=2^3(8), kib=2^13(8*1024), mib=2^23, gib=2^33
    constexpr int bit_shift(MemoryUnit u) noexcept {
        using U = MemoryUnit;
        switch (u) {
        case U::bit:  return 0;
        case U::byte: return 3;
        case U::kib:  return 13;
        case U::mib:  return 23;
        case U::gib:  return 33;
        }
        return 0;
    }

    constexpr int64_t convert(const int64_t value,
                              const MemoryUnit src,
                              const MemoryUnit dst) noexcept {
        const int delta = bit_shift(src) - bit_shift(dst);
        return delta >= 0 ? (value << delta) : (value >> -delta);
    }
}
#endif // REVAL_RAVEL_UNIT_MEMORY_UTILS_H