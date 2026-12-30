#pragma once

#include <pqrs/osx/cg_event/aux_control_button.hpp>

namespace krbn {
// Match display brightness only, including Apple's vendor usages. F1/F2
// and keyboard illumination must remain available to the manipulator pipeline.
[[nodiscard]] inline bool is_display_brightness_usage(const pqrs::hid::usage_pair& usage_pair) {
  auto button = pqrs::osx::cg_event::make_aux_control_button(usage_pair.get_usage_page(),
                                                          usage_pair.get_usage());
  return button == pqrs::osx::cg_event::aux_control_button::brightness_up ||
         button == pqrs::osx::cg_event::aux_control_button::brightness_down;
}
} // namespace krbn
