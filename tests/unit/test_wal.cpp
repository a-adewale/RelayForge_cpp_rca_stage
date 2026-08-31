#include "relayforge/storage/wal_writer.hpp"
#include "../test_support.hpp"
int main(){relayforge::WalWriter w;relayforge::EventEnvelope e{7,"t","p"};w.append(e,"d");auto s=w.snapshot();RF_CHECK(s.size()==1);RF_CHECK(s[0].topic=="t");RF_CHECK(s[0].payload=="p");return 0;}
