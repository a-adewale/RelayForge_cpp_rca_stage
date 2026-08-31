#include "relayforge/ingress/buffer_pool.hpp"
#include <stdexcept>
namespace relayforge {
BufferPool::BufferPool(std::size_t n,std::size_t sz){blocks_.resize(n);for(auto&b:blocks_)b.resize(sz);for(std::size_t i=0;i<n;++i)free_.push_back(n-1-i);}
BufferPool::BorrowedBuffer BufferPool::acquire(){std::unique_lock lk(mu_);cv_.wait(lk,[&]{return !free_.empty();});auto i=free_.back();free_.pop_back();return BorrowedBuffer(this,i);}
std::size_t BufferPool::available() const{std::scoped_lock lk(mu_);return free_.size();}
void BufferPool::give_back(std::size_t i){{std::scoped_lock lk(mu_);free_.push_back(i);}cv_.notify_one();}
std::span<std::byte> BufferPool::BorrowedBuffer::writable(){if(!pool_)throw std::logic_error("released buffer");return pool_->blocks_[index_];}
std::span<const std::byte> BufferPool::BorrowedBuffer::view(std::size_t n) const{if(!pool_||n>pool_->blocks_[index_].size())throw std::logic_error("bad view");return {pool_->blocks_[index_].data(),n};}
void BufferPool::BorrowedBuffer::release(){if(pool_){pool_->give_back(index_);pool_=nullptr;}}
}
