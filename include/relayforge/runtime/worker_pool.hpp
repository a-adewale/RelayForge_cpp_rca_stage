#pragma once
#include <atomic>
#include <functional>
#include <thread>
#include <vector>
namespace relayforge {
class WorkerPool{public:WorkerPool()=default;~WorkerPool(){stop();}void start(std::size_t n,std::function<void()> fn);void stop();private:std::atomic<bool>running_{};std::vector<std::thread>threads_;};
}
