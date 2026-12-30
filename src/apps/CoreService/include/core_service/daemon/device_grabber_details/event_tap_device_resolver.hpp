#pragma once

#include "types.hpp"
#include <optional>

namespace krbn::core_service::daemon::device_grabber_details {
// CGEventTap does not report a source device. We can still recover a useful
// device id when exactly one physical keyboard is left unseized: all keyboard
// events visible to the tap must then come from that keyboard (virtual-HID
// events are filtered before they reach the grabber).
template <typename Entries>
[[nodiscard]] std::optional<device_id> resolve_event_tap_keyboard_device_id(const Entries& entries) {
  std::optional<device_id> result;

  for (const auto& [device_id, entry] : entries) {
    if (!entry->uses_cgeventtap_fallback()) {
      continue;
    }

    // CGEventTap does not expose a source device, so this mode is safe only
    // when exactly one keyboard explicitly opts into it.
    if (result) {
      return std::nullopt;
    }

    result = device_id;
  }

  return result;
}
} // namespace krbn::core_service::daemon::device_grabber_details
