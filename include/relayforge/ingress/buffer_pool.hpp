#pragma once
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <span>
#include <vector>
namespace relayforge {
class BufferPool {
 public:
  class BorrowedBuffer {
   public:
    BorrowedBuffer()=default; BorrowedBuffer(BufferPool* p,std::size_t i):pool_(p),index_(i){}
    BorrowedBuffer(const BorrowedBuffer&)=delete; BorrowedBuffer& operator=(const BorrowedBuffer&)=delete;
    BorrowedBuffer(BorrowedBuffer&& o) noexcept:pool_(o.pool_),index_(o.index_){o.pool_=nullptr;}
    BorrowedBuffer& operator=(BorrowedBuffer&& o) noexcept { if(this!=&o){release();pool_=o.pool_;index_=o.index_;o.pool_=nullptr;}return *this; }
    ~BorrowedBuffer(){release();}
    std::span<std::byte> writable(); std::span<const std::byte> view(std::size_t n) const;
   private: void release(); BufferPool* pool_{}; std::size_t index_{};
  };
  BufferPool(std::size_t blocks,std::size_t block_size);
  BorrowedBuffer acquire();
  std::size_t available() const;
 private:
  friend class BorrowedBuffer; void give_back(std::size_t i);
  mutable std::mutex mu_; std::condition_variable cv_; std::vector<std::vector<std::byte>> blocks_; std::vector<std::size_t> free_;
};
}
