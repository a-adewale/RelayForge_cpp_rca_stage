#pragma once
#include "relayforge/core/status.hpp"
#include "relayforge/dedup/dedup_window.hpp"
#include "relayforge/ingress/buffer_pool.hpp"
#include "relayforge/protocol/frame.hpp"
#include "relayforge/routing/router.hpp"
#include "relayforge/runtime/bounded_queue.hpp"
#include "relayforge/storage/wal_writer.hpp"
#include "relayforge/telemetry/metrics.hpp"
#include <atomic>
#include <cstddef>
#include <span>
#include <thread>
namespace relayforge {
class Gateway {
 public:
  Gateway(std::size_t pool_blocks,std::size_t max_frame,std::size_t queue_capacity,std::vector<RouteRule> rules);
  ~Gateway();
  Status ingest_async(std::span<const std::byte> wire);
  Status ingest_sync(std::span<const std::byte> wire);
  bool drain_one();
  void start_workers(std::size_t n); void stop_workers();
  const WalWriter& wal() const{return wal_;} MetricsSnapshot metrics()const{return metrics_.snapshot();} std::size_t queue_size()const{return queue_.size();}
 private:
  Status handle(const EventEnvelope& e);
  BufferPool pool_; BoundedQueue<EventEnvelope> queue_; Router router_; WalWriter wal_; DedupWindow dedup_{8192}; Metrics metrics_; std::atomic<bool>running_{}; std::vector<std::thread>workers_;
};
}
