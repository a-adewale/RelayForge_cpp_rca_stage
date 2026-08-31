#pragma once
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <optional>
namespace relayforge {
template<class T> class BoundedQueue {
 public: explicit BoundedQueue(std::size_t cap):cap_(cap){}
  bool push(T v){std::unique_lock lk(mu_);if(closed_||q_.size()>=cap_)return false;q_.push_back(std::move(v));cv_.notify_one();return true;}
  std::optional<T> pop(){std::unique_lock lk(mu_);cv_.wait(lk,[&]{return closed_||!q_.empty();});if(q_.empty())return std::nullopt;T v=std::move(q_.front());q_.pop_front();return v;}
  std::optional<T> try_pop(){std::scoped_lock lk(mu_);if(q_.empty())return std::nullopt;T v=std::move(q_.front());q_.pop_front();return v;}
  void close(){{std::scoped_lock lk(mu_);closed_=true;}cv_.notify_all();}
  std::size_t size() const{std::scoped_lock lk(mu_);return q_.size();}
 private: std::size_t cap_; mutable std::mutex mu_; std::condition_variable cv_; std::deque<T> q_; bool closed_{};
};
}
