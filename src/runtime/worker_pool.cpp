#include "relayforge/runtime/worker_pool.hpp"
namespace relayforge {void WorkerPool::start(std::size_t n,std::function<void()>f){running_=true;for(std::size_t i=0;i<n;++i)threads_.emplace_back([this,f]{while(running_)f();});}void WorkerPool::stop(){if(!running_.exchange(false))return;for(auto&t:threads_)if(t.joinable())t.join();threads_.clear();}}
