#pragma once
#include "relayforge/protocol/frame.hpp"
#include <cstdint>
#include <fstream>
#include <optional>
#include <string>
namespace relayforge {
struct TraceEvent{std::uint64_t timestamp_ns{};std::uint32_t connection_id{};OwnedEvent event;};
class TraceReader{public:explicit TraceReader(const std::string&path);std::optional<TraceEvent> next();std::uint32_t count()const{return count_;}private:std::ifstream in_;std::uint32_t count_{};std::uint32_t read_{};};
}
