#include "relayforge/service/gateway.hpp"
#include "relayforge/core/hash.hpp"
#include "relayforge/protocol/frame_codec.hpp"
#include <cstring>
#include <exception>
namespace relayforge {
Gateway::Gateway(std::size_t n,std::size_t frame,std::size_t q,std::vector<RouteRule> rules):pool_(n,frame),queue_(q),router_(std::move(rules)){}
Gateway::~Gateway(){stop_workers();}
Status Gateway::ingest_async(std::span<const std::byte> wire){
  auto b=pool_.acquire(); if(wire.size()>b.writable().size()) return {StatusCode::invalid_frame,"frame too large"};
  std::memcpy(b.writable().data(),wire.data(),wire.size());
  try {
    auto e=decode_frame(b.view(wire.size()));
    // The queue intentionally stores a lightweight envelope. Ingress returns the pooled block
    // when this function exits; worker-side code is expected to respect the envelope's lifetime contract.
    if(!queue_.push(e)){metrics_.queue_full();return{StatusCode::queue_full,"queue full"};}
    metrics_.accepted();return Status::Ok();
  } catch(const std::exception& ex){metrics_.decode_error();return{StatusCode::invalid_frame,ex.what()};}
}
Status Gateway::ingest_sync(std::span<const std::byte> wire){
  auto b=pool_.acquire(); if(wire.size()>b.writable().size()) return {StatusCode::invalid_frame,"frame too large"};std::memcpy(b.writable().data(),wire.data(),wire.size());
  try{auto e=decode_frame(b.view(wire.size()));metrics_.accepted();return handle(e);}catch(const std::exception&ex){metrics_.decode_error();return{StatusCode::invalid_frame,ex.what()};}
}
Status Gateway::handle(const EventEnvelope&e){auto id=stable_hash(e.topic)^e.sequence;if(!dedup_.first(id)){metrics_.duplicate();return{StatusCode::duplicate,"duplicate"};}wal_.append(e,router_.destination(e.topic));metrics_.persisted();return Status::Ok();}
bool Gateway::drain_one(){auto e=queue_.try_pop();if(!e)return false;handle(*e);return true;}
void Gateway::start_workers(std::size_t n){if(running_.exchange(true))return;for(std::size_t i=0;i<n;++i)workers_.emplace_back([this]{while(running_){auto e=queue_.pop();if(!e)break;handle(*e);}});}
void Gateway::stop_workers(){if(!running_.exchange(false))return;queue_.close();for(auto&t:workers_)if(t.joinable())t.join();workers_.clear();}
}
