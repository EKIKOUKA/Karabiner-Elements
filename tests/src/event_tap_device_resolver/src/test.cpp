#include "core_service/daemon/device_grabber_details/event_tap_device_resolver.hpp"
#include <boost/ut.hpp>
#include <map>
#include <memory>

namespace {
struct entry final {
  bool fallback;

  bool uses_cgeventtap_fallback() const { return fallback; }
};

using entries = std::map<krbn::device_id, std::shared_ptr<entry>>;

void add(entries& values,
         uint64_t id,
         bool fallback) {
  values.emplace(krbn::device_id(id),
                 std::make_shared<entry>(entry{fallback}));
}
} // namespace

int main() {
  using namespace boost::ut;
  using namespace boost::ut::literals;
  using krbn::core_service::daemon::device_grabber_details::resolve_event_tap_keyboard_device_id;

  "one opted-in keyboard is resolved"_test = [] {
    entries values;
    add(values, 1, false);
    add(values, 2, true);
    add(values, 3, false);
    expect(resolve_event_tap_keyboard_device_id(values) == krbn::device_id(2));
  };

  "multiple opted-in keyboards make the source ambiguous"_test = [] {
    entries values;
    add(values, 2, true);
    add(values, 3, true);
    expect(!resolve_event_tap_keyboard_device_id(values));
  };

  "no opted-in keyboard has no inferred source"_test = [] {
    entries values;
    add(values, 1, false);
    add(values, 2, false);
    expect(!resolve_event_tap_keyboard_device_id(values));
  };
}
