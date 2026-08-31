#include "relayforge/service/gateway.hpp"
#include "relayforge/protocol/frame.hpp"
#include "../test_support.hpp"
#include <string>
int main(){
  using namespace relayforge;
  Gateway g(1,8192,16,{{"orders.","orders"}});
  // Queue several different frames before allowing the consumer to materialize them.
  // With one ingress block this gives the lifetime boundary maximum pressure while staying deterministic.
  for(std::uint64_t i=1;i<=6;++i){OwnedEvent e{i,"orders.created","event-"+std::to_string(i)+std::string(128,char('A'+i))};auto f=encode_frame(e);RF_CHECK(g.ingest_async(f));}
  while(g.drain_one()){}
  auto rows=g.wal().snapshot();RF_CHECK(rows.size()==6);
  for(std::size_t i=0;i<rows.size();++i){
    auto expected="event-"+std::to_string(i+1)+std::string(128,char('A'+i+1));
    RF_CHECK(rows[i].sequence==i+1);
    RF_CHECK(rows[i].topic=="orders.created");
    RF_CHECK(rows[i].payload==expected);
  }
  return 0;
}
