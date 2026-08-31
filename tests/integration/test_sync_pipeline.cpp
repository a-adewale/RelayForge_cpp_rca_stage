#include "relayforge/service/gateway.hpp"
#include "relayforge/protocol/frame.hpp"
#include "../test_support.hpp"
int main(){relayforge::Gateway g(1,4096,8,{{"orders.","orders"}});for(std::uint64_t i=1;i<=100;++i){relayforge::OwnedEvent e{i,"orders.created","payload-"+std::to_string(i)};auto f=relayforge::encode_frame(e);RF_CHECK(g.ingest_sync(f));}auto rows=g.wal().snapshot();RF_CHECK(rows.size()==100);RF_CHECK(rows.front().payload=="payload-1");RF_CHECK(rows.back().payload=="payload-100");return 0;}
