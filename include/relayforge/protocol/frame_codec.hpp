#pragma once
#include "relayforge/protocol/frame.hpp"
#include <span>
namespace relayforge { EventEnvelope decode_frame(std::span<const std::byte> bytes); }
