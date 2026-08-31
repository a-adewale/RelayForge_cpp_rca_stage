#include "relayforge/service/gateway.hpp"
#include "relayforge/protocol/frame.hpp"
#include <iostream>
int main(){using namespace relayforge;Gateway g(64,1<<20,4096,{{"orders.","orders"},{"audit.","audit"}});g.start_workers(4);for(std::uint64_t i=1;i<=1000;++i){OwnedEvent e{i,"orders.created","payload-"+std::to_string(i)};auto f=encode_frame(e);auto s=g.ingest_async(f);if(!s)std::cerr<<s.message<<'\n';}g.stop_workers();std::cout<<"persisted="<<g.wal().size()<<"\n";}
