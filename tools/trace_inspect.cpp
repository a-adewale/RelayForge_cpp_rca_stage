#include "relayforge/trace/trace_reader.hpp"
#include <iostream>
int main(int argc,char**argv){if(argc!=2){std::cerr<<"usage: trace-inspect file.rft\n";return 2;}relayforge::TraceReader r(argv[1]);std::size_t bytes=0;while(auto e=r.next())bytes+=e->event.payload.size();std::cout<<"records="<<r.count()<<" payload_bytes="<<bytes<<"\n";}
