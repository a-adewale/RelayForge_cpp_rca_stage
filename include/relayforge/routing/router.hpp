#pragma once
#include <string>
#include <string_view>
#include <vector>
namespace relayforge {
struct RouteRule{std::string prefix;std::string destination;};
class Router{
 public: explicit Router(std::vector<RouteRule> rules); std::string_view destination(std::string_view topic) const noexcept;
 private: std::vector<RouteRule> rules_;
};
}
