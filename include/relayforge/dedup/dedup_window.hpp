#pragma once
#include <cstddef>
#include <cstdint>
#include <deque>
#include <mutex>
#include <unordered_set>
namespace relayforge {
class DedupWindow{public:explicit DedupWindow(std::size_t c):cap_(c){}bool first(std::uint64_t id){std::scoped_lock lk(mu_);if(seen_.contains(id))return false;seen_.insert(id);order_.push_back(id);if(order_.size()>cap_){seen_.erase(order_.front());order_.pop_front();}return true;}private:std::size_t cap_;std::mutex mu_;std::deque<std::uint64_t> order_;std::unordered_set<std::uint64_t> seen_;};
}
