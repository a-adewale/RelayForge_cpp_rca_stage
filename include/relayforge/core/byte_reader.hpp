#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <stdexcept>
namespace relayforge {
class ByteReader {
 public: explicit ByteReader(std::span<const std::byte> s):s_(s){}
  template<class T> T little(){ if(pos_+sizeof(T)>s_.size()) throw std::out_of_range("short frame"); T v{}; std::memcpy(&v,s_.data()+pos_,sizeof(T)); pos_+=sizeof(T); return v; }
  std::span<const std::byte> bytes(std::size_t n){ if(pos_+n>s_.size()) throw std::out_of_range("short frame"); auto r=s_.subspan(pos_,n);pos_+=n;return r; }
  std::size_t remaining() const{return s_.size()-pos_;}
 private: std::span<const std::byte> s_; std::size_t pos_{};
};
}
