#include "relayforge/service/gateway.hpp"
#include "relayforge/protocol/frame.hpp"
#include <chrono>
#include <iostream>
int main(){using namespace relayforge;Gateway g(128,1<<20,8192,{{"bench.","bench"}});g.start_workers(4);auto t0=std::chrono::steady_clock::now();for(std::uint64_t i=0;i<100000;++i){OwnedEvent e{i+1,"bench.event",std::string(512,'x')};auto f=encode_frame(e);while(!g.ingest_async(f)){} }g.stop_workers();auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-t0).count();std::cout<<"events=100000 ms="<<ms<<"\n";}
