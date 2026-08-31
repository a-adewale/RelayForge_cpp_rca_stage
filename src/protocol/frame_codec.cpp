#include "relayforge/protocol/frame_codec.hpp"
#include "relayforge/core/byte_reader.hpp"
#include "relayforge/core/crc32.hpp"
#include <cstring>
#include <stdexcept>
namespace relayforge {
static constexpr std::uint32_t magic=0x31464752u; // RGF1
std::vector<std::byte> encode_frame(const OwnedEvent& e){
  const auto n=4+8+2+4+e.topic.size()+e.payload.size()+4; std::vector<std::byte> out(n); std::size_t p=0;
  auto put=[&](auto v){std::memcpy(out.data()+p,&v,sizeof(v));p+=sizeof(v);};
  put(magic);put(e.sequence);auto tl=static_cast<std::uint16_t>(e.topic.size());auto pl=static_cast<std::uint32_t>(e.payload.size());put(tl);put(pl);
  std::memcpy(out.data()+p,e.topic.data(),tl);p+=tl;std::memcpy(out.data()+p,e.payload.data(),pl);p+=pl;
  auto c=crc32(std::span<const std::byte>(out.data(),p));put(c);return out;
}
EventEnvelope decode_frame(std::span<const std::byte> bytes){
  ByteReader r(bytes); if(r.little<std::uint32_t>()!=magic) throw std::runtime_error("bad magic");
  auto seq=r.little<std::uint64_t>(); auto tl=r.little<std::uint16_t>(); auto pl=r.little<std::uint32_t>();
  auto t=r.bytes(tl); auto p=r.bytes(pl); auto expected=r.little<std::uint32_t>();
  auto body_len=bytes.size()-4; if(r.remaining()!=0 || crc32(bytes.first(body_len))!=expected) throw std::runtime_error("bad crc");
  return {seq, std::string_view(reinterpret_cast<const char*>(t.data()),t.size()), std::string_view(reinterpret_cast<const char*>(p.data()),p.size())};
}
}
