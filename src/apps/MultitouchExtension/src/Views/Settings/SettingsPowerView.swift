import SwiftUI

struct SettingsPowerView: View {
  @ObservedObject private var userSettings = UserSettings.shared

  var body: some View {
    VStack(alignment: .leading, spacing: 25.0) {
      GroupBox(label: AppLocalizedText("multitouch_extension.tab.power")) {
        VStack(alignment: .leading, spacing: 30.0) {
          VStack(alignment: .leading) {
            HStack {
              Toggle(isOn: $userSettings.allowUserInteractiveActivity) {
                AppLocalizedText("multitouch_extension.power.enable")
              }
              .switchToggleStyle()
            }

            AppLocalizedLabel(
              "multitouch_extension.power.warning",
              systemImage: WarningBorder.icon
            )
            .modifier(WarningBorder())
          }

          if userSettings.allowUserInteractiveActivity {
            HStack {
              Toggle(isOn: $userSettings.keepUserInteractiveActivityDuringDisplaySleep) {
                AppLocalizedText("multitouch_extension.power.display_sleep")
              }
              .switchToggleStyle()
            }
          }
        }
        .frame(maxWidth: .infinity, alignment: .leading)
        .padding()
      }
    }
  }
}
