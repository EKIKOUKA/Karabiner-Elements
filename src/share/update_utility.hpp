#pragma once

#include "logger.hpp"
#include "monitor/configuration_monitor.hpp"
#include <cstdlib>
#include <pqrs/osx/workspace.hpp>
#include <string>

namespace krbn {
class update_utility final {
public:
  static void check_for_updates_in_background() {
    launch_updater("checkForUpdatesInBackground", false);
  }

  static void check_for_updates_stable_only() {
    launch_updater("checkForUpdatesStableOnly", true);
  }

  static void check_for_updates_with_beta_version() {
    launch_updater("checkForUpdatesWithBetaVersion", true);
  }

private:
  static void launch_updater(const std::string& argument,
                             bool activates) {
    // Dev packages are rebuilt locally so an upstream update cannot replace custom changes.
    (void)argument;
    (void)activates;
  }
};
} // namespace krbn
