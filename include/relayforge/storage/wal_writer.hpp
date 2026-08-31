#pragma once
#include "relayforge/protocol/frame.hpp"
#include <mutex>
#include <string>
#include <vector>
namespace relayforge {
struct WalRecord{std::uint64_t sequence{};std::string destination;std::string topic;std::string payload;};
class WalWriter{
 public: void append(const EventEnvelope& e,std::string_view destination); std::vector<WalRecord> snapshot() const; std::size_t size() const;
 private: mutable std::mutex mu_; std::vector<WalRecord> rows_;
};
}
