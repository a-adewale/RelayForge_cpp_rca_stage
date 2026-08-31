#include "relayforge/storage/checkpoint_store.hpp"
namespace relayforge {bool CheckpointStore::advance(const std::string&p,std::uint64_t s){std::scoped_lock lk(mu_);auto&v=map_[p];if(s<=v)return false;v=s;return true;}std::uint64_t CheckpointStore::get(const std::string&p)const{std::scoped_lock lk(mu_);auto i=map_.find(p);return i==map_.end()?0:i->second;}}
