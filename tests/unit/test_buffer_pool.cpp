#include "relayforge/ingress/buffer_pool.hpp"
#include "../test_support.hpp"
int main(){relayforge::BufferPool p(2,64);RF_CHECK(p.available()==2);{auto a=p.acquire();RF_CHECK(p.available()==1);auto w=a.writable();w[0]=std::byte{0x2a};RF_CHECK(a.view(1)[0]==std::byte{0x2a});}RF_CHECK(p.available()==2);return 0;}
