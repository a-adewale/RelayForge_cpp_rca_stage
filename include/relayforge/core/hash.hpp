#pragma once
#include <cstdint>
#include <string_view>
namespace relayforge {
inline std::uint64_t stable_hash(std::string_view s) noexcept {
  std::uint64_t h=1469598103934665603ull; for(unsigned char c:s){h^=c;h*=1099511628211ull;} return h;
}
}
