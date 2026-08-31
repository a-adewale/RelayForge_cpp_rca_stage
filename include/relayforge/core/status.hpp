#pragma once
#include <string>
namespace relayforge {
enum class StatusCode { ok, invalid_frame, queue_full, duplicate, io_error, stopped };
struct Status {
  StatusCode code{StatusCode::ok};
  std::string message{};
  explicit operator bool() const noexcept { return code == StatusCode::ok; }
  static Status Ok() { return {}; }
};
}
