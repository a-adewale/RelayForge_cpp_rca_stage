#include "relayforge/routing/router.hpp"
#include <algorithm>
namespace relayforge {
Router::Router(std::vector<RouteRule> r):rules_(std::move(r)){std::sort(rules_.begin(),rules_.end(),[](auto&a,auto&b){return a.prefix.size()>b.prefix.size();});}
std::string_view Router::destination(std::string_view t) const noexcept{for(auto&r:rules_)if(t.starts_with(r.prefix))return r.destination;static constexpr std::string_view d="default";return d;}
}
