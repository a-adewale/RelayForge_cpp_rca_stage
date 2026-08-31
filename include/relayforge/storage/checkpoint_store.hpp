#pragma once
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
namespace relayforge {
class CheckpointStore{public:bool advance(const std::string&partition,std::uint64_t seq);std::uint64_t get(const std::string&partition)const;private:mutable std::mutex mu_;std::unordered_map<std::string,std::uint64_t> map_;};
}
