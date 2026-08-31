#pragma once
#include <atomic>
#include <cstdint>
namespace relayforge {
struct MetricsSnapshot{std::uint64_t accepted{},duplicates{},queue_full{},decode_errors{},persisted{};};
class Metrics{public:void accepted(){++a_;}void duplicate(){++d_;}void queue_full(){++q_;}void decode_error(){++e_;}void persisted(){++p_;}MetricsSnapshot snapshot()const{return{a_,d_,q_,e_,p_};}private:std::atomic<std::uint64_t>a_{},d_{},q_{},e_{},p_{};};
}
