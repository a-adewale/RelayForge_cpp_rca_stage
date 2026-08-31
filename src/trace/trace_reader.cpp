#include "relayforge/trace/trace_reader.hpp"
#include <array>
#include <stdexcept>
namespace relayforge {
template<class T>static T rd(std::ifstream&f){T v{};f.read(reinterpret_cast<char*>(&v),sizeof(v));if(!f)throw std::runtime_error("short trace");return v;}
TraceReader::TraceReader(const std::string&p):in_(p,std::ios::binary){std::array<char,4>m{};in_.read(m.data(),4);if(std::string_view(m.data(),4)!="RFT1")throw std::runtime_error("bad trace");count_=rd<std::uint32_t>(in_);}
std::optional<TraceEvent> TraceReader::next(){if(read_++>=count_)return std::nullopt;TraceEvent x;x.timestamp_ns=rd<std::uint64_t>(in_);x.connection_id=rd<std::uint32_t>(in_);auto tl=rd<std::uint16_t>(in_);auto pl=rd<std::uint32_t>(in_);x.event.sequence=read_;x.event.topic.resize(tl);x.event.payload.resize(pl);in_.read(x.event.topic.data(),tl);in_.read(x.event.payload.data(),pl);if(!in_)throw std::runtime_error("short trace body");return x;}
}
