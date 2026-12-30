import SwiftUI

struct AccessibilityPermissionButton: View {
  private var localizationKey: String {
    if #available(macOS 27.3, *) {
      "settings.expert.accessibility_monitoring.open_protection_override"
    } else if #available(macOS 27.0, *) {
      "settings.setup.system_settings.open_device_control_and_data_access"
    } else {
      "settings.setup.system_settings.open_accessibility"
    }
  }

  var body: some View {
    OpenSystemSettingsButton(
      url: "x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility",
      label: {
        AppLocalizedConstrainedLabel(localizationKey, systemImage: "arrow.forward.circle.fill")
      }
    )
  }
}
