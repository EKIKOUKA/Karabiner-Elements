#include "display_brightness_passthrough.hpp"
#include <boost/ut.hpp>

int main() {
  using namespace boost::ut;
  using namespace boost::ut::literals;
  using namespace pqrs::hid;

  "recognizes display brightness usages"_test = [] {
    for (const auto& pair : {
             usage_pair(usage_page::consumer, usage::consumer::display_brightness_increment),
             usage_pair(usage_page::consumer, usage::consumer::display_brightness_decrement),
             usage_pair(usage_page::apple_vendor_keyboard, usage::apple_vendor_keyboard::brightness_up),
             usage_pair(usage_page::apple_vendor_keyboard, usage::apple_vendor_keyboard::brightness_down),
             usage_pair(usage_page::apple_vendor_top_case, usage::apple_vendor_top_case::brightness_up),
             usage_pair(usage_page::apple_vendor_top_case, usage::apple_vendor_top_case::brightness_down),
         }) {
      expect(krbn::is_display_brightness_usage(pair));
    }
  };

  "does not classify other keys as display brightness"_test = [] {
    for (const auto& pair : {
             usage_pair(usage_page::keyboard_or_keypad, usage::keyboard_or_keypad::keyboard_f1),
             usage_pair(usage_page::keyboard_or_keypad, usage::keyboard_or_keypad::keyboard_f2),
             usage_pair(usage_page::keyboard_or_keypad, usage::keyboard_or_keypad::keyboard_left_gui),
             usage_pair(usage_page::keyboard_or_keypad, usage::keyboard_or_keypad::keyboard_right_gui),
             usage_pair(usage_page::keyboard_or_keypad, usage::value_t(0x90)), // JIS kana
             usage_pair(usage_page::keyboard_or_keypad, usage::value_t(0x91)), // JIS eisuu
             usage_pair(usage_page::consumer, usage::consumer::volume_increment),
             usage_pair(usage_page::consumer, usage::consumer::volume_decrement),
             usage_pair(usage_page::apple_vendor_top_case, usage::apple_vendor_top_case::illumination_up),
             usage_pair(usage_page::apple_vendor_top_case, usage::apple_vendor_top_case::illumination_down),
             usage_pair(usage_page::consumer, usage::value_t(0xffff)),
         }) {
      expect(!krbn::is_display_brightness_usage(pair));
    }
  };
}
