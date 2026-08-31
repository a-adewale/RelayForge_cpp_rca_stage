#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
namespace relayforge { std::uint32_t crc32(std::span<const std::byte> data) noexcept; }
