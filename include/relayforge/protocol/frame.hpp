#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
namespace relayforge {
struct OwnedEvent { std::uint64_t sequence{}; std::string topic; std::string payload; };
struct EventEnvelope {
  std::uint64_t sequence{};
  std::string_view topic;
  std::string_view payload;
};
std::vector<std::byte> encode_frame(const OwnedEvent& e);
}
