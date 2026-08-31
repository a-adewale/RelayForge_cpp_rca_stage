#include "relayforge/storage/wal_writer.hpp"
namespace relayforge {
void WalWriter::append(const EventEnvelope&e,std::string_view d){std::scoped_lock lk(mu_);rows_.push_back({e.sequence,std::string(d),std::string(e.topic),std::string(e.payload)});}
std::vector<WalRecord> WalWriter::snapshot() const{std::scoped_lock lk(mu_);return rows_;}
std::size_t WalWriter::size() const{std::scoped_lock lk(mu_);return rows_.size();}
}
