#pragma once
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/components/text/text.h"
#include "esphome/components/smart_display/plugin_api.h"
#include <cstdint>
#include <string>

namespace esphome::locked_card {

// The plugin: one tile type ("card") that draws the parts a sensor lists in its attribute `elements`, like the Custom
// card, but only after the right PIN. A tap on a locked tile opens the keypad ("unlock"). The right PIN unlocks every
// tile of the same group until the time set in the tile has passed or the screen goes to standby.
//
// The PIN: the tile's own (its option `pin`, shared by its group), else the screen's (the setting "Locked card PIN",
// a text entity of plugin.yaml). Neither: the tile is not locked.
// Something with a key that lit up when it was tapped, to go back a moment later.
struct Lit {
  virtual ~Lit() = default;
  virtual void unlight() = 0;
};

class LockedCard : public Component, public tessera::Plugin {
 public:
  // A key lights up when it is tapped, as on a phone, and goes back at the next interval (a quarter of a second on).
  void lit(Lit *what, uint32_t now_ms) {
    lit_ = what;
    lit_ms_ = now_ms;
  }
  void forget(Lit *what) {
    if (lit_ == what) lit_ = nullptr;
  }
  void on_interval(uint32_t now_ms) override {
    if (lit_ && now_ms - lit_ms_ >= 150) {
      Lit *what = lit_;
      lit_ = nullptr;
      what->unlight();
    }
  }
  static constexpr int MAX_TILES = 64;
  static constexpr int MAX_GROUPS = 8;

  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void set_screen_pin(text::Text *pin) { screen_pin_ = pin; }

  // Standby locks every group at once: the cards close by themselves, the tiles show the lock on their next tick.
  void on_standby(bool dark) override {
    if (!dark) return;
    for (auto &g : groups_) g.until_ms = 0;
  }

  // A tile tells its group, its own PIN (may be empty) and how long it stays open, by its index in the layout, so the
  // keypad (a card, which gets no options) knows them too.
  void remember(int tile, const std::string &group, const std::string &pin, uint32_t seconds) {
    const int g = group_of(group);
    if (tile >= 0 && tile < MAX_TILES) {
      tile_group_[tile] = static_cast<int8_t>(g);
      seconds_[tile] = seconds ? seconds : 60;
    }
    if (g >= 0 && !pin.empty()) groups_[g].pin = pin;
  }

  // The PIN that opens this tile, "" when it has none.
  std::string pin(int tile) const {
    const int g = group(tile);
    if (g >= 0 && !groups_[g].pin.empty()) return groups_[g].pin;
    return screen_pin();
  }
  bool unlocked(int tile) const {
    const int g = group(tile);
    return g >= 0 && groups_[g].until_ms != 0 && static_cast<int32_t>(groups_[g].until_ms - millis()) > 0;
  }
  void unlock(int tile) {
    const int g = group(tile);
    if (g >= 0) groups_[g].until_ms = millis() + seconds(tile) * 1000u;
  }
  // Lock a tile's group again at once (a tap on its countdown).
  void lock(int tile) {
    const int g = group(tile);
    if (g >= 0) groups_[g].until_ms = 0;
  }
  // How many seconds an open tile stays open; 0 for a locked one.
  uint32_t seconds_left(int tile) const {
    if (!unlocked(tile)) return 0;
    return (groups_[group(tile)].until_ms - millis() + 999) / 1000;
  }

  // Five wrong PINs in a row: the keypad waits 30 seconds before it takes another.
  bool waiting() const { return static_cast<int32_t>(wait_until_ms_ - millis()) > 0; }
  uint32_t wait_seconds() const { return waiting() ? (wait_until_ms_ - millis() + 999) / 1000 : 0; }
  void wrong() {
    if (++wrong_ >= 5) {
      wrong_ = 0;
      wait_until_ms_ = millis() + 30000;
    }
  }
  void right() { wrong_ = 0; }

 private:
  struct Group {
    std::string name, pin;
    uint32_t until_ms = 0;
    bool used = false;
  };

  // Only the digits, at most eight.
  static std::string digits(const std::string &text) {
    std::string out;
    for (char ch : text)
      if (ch >= '0' && ch <= '9' && out.size() < 8) out += ch;
    return out;
  }
  std::string screen_pin() const { return screen_pin_ ? digits(screen_pin_->state) : std::string(); }
  int group(int tile) const { return tile >= 0 && tile < MAX_TILES ? tile_group_[tile] : 0; }
  uint32_t seconds(int tile) const { return tile >= 0 && tile < MAX_TILES && seconds_[tile] ? seconds_[tile] : 60; }

  // A group by its name ("" is the screen's own group); more than MAX_GROUPS names share the last one.
  int group_of(const std::string &name) {
    for (int i = 0; i < MAX_GROUPS; i++)
      if (groups_[i].used && groups_[i].name == name) return i;
    for (int i = 0; i < MAX_GROUPS; i++)
      if (!groups_[i].used) {
        groups_[i].used = true;
        groups_[i].name = name;
        return i;
      }
    return MAX_GROUPS - 1;
  }

  text::Text *screen_pin_{};
  Group groups_[MAX_GROUPS];
  int8_t tile_group_[MAX_TILES] = {};
  uint32_t seconds_[MAX_TILES] = {};
  uint32_t wait_until_ms_ = 0;
  Lit *lit_ = nullptr;
  uint32_t lit_ms_ = 0;
  int wrong_ = 0;
};

}  // namespace esphome::locked_card
