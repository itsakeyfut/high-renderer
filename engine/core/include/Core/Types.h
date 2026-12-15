#pragma once

#include <cstdint>

// UE の int32 / uint8 なとに合わせた、サイズが決まった整数型の別名。
// Vulkan の構造体や GPU に渡すデータでは、サイズを型名から読めるようにする。
using int8 = std::int8_t;
using int16 = std::int16_t;
using int32 = std::int32_t;
using int64 = std::int64_t;

using uint8 = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;

static_assert(sizeof(int8) == 1 && sizeof(int16) == 2 && sizeof(int32) == 4 && sizeof(int64) == 8);
static_assert(sizeof(uint8) == 1 && sizeof(uint16) == 2 && sizeof(uint32) == 4 &&
              sizeof(uint64) == 8);
