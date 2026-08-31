#pragma once
#include <chrono>
#include <cstdint>
namespace relayforge {
struct Clock { virtual ~Clock()=default; virtual std::uint64_t now_ns() const=0; };
struct SteadyClock final:Clock { std::uint64_t now_ns() const override { return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); } };
}
