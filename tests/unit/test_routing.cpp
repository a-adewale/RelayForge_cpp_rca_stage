#include "relayforge/routing/router.hpp"
#include "../test_support.hpp"
int main(){relayforge::Router r({{"orders.","orders"},{"orders.eu.","eu"}});RF_CHECK(r.destination("orders.eu.created")=="eu");RF_CHECK(r.destination("orders.us.created")=="orders");RF_CHECK(r.destination("misc")=="default");return 0;}
