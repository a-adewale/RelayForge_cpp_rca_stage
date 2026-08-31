#include "relayforge/core/crc32.hpp"
namespace relayforge {
std::uint32_t crc32(std::span<const std::byte> data) noexcept {
  std::uint32_t crc=0xffffffffu;
  for(auto b:data){ crc^=std::to_integer<std::uint8_t>(b); for(int i=0;i<8;++i) crc=(crc>>1)^((crc&1)?0xedb88320u:0u); }
  return ~crc;
}
}
