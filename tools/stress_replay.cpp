#include "relayforge/service/gateway.hpp"
#include "relayforge/protocol/frame.hpp"
#include "relayforge/trace/trace_reader.hpp"
#include <iostream>
int main(int argc,char**argv){if(argc!=2){std::cerr<<"usage: stress-replay file.rft\n";return 2;}relayforge::Gateway g(32,1<<20,2048,{{"orders.","orders"},{"telemetry.","telemetry"}});g.start_workers(4);relayforge::TraceReader r(argv[1]);while(auto x=r.next()){auto f=relayforge::encode_frame(x->event);auto s=g.ingest_async(f);if(!s&&s.code!=relayforge::StatusCode::queue_full){std::cerr<<s.message<<"\n";return 1;}}g.stop_workers();std::cout<<"persisted="<<g.wal().size()<<"\n";}
