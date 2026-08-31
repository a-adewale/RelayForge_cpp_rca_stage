#include "relayforge/protocol/frame.hpp"
#include "relayforge/protocol/frame_codec.hpp"
#include "../test_support.hpp"
int main(){relayforge::OwnedEvent e{42,"orders.created","hello"};auto f=relayforge::encode_frame(e);auto d=relayforge::decode_frame(f);RF_CHECK(d.sequence==42);RF_CHECK(d.topic=="orders.created");RF_CHECK(d.payload=="hello");return 0;}
