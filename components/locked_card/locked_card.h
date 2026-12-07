#pragma once
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/components/smart_display/plugin_api.h"
#include <cstdint>
#include <string>

namespace esphome::locked_card {

// The plugin: one tile type ("card") that draws the parts a sensor lists in its attribute `elements`, like the Custom
// card, but only after the right PIN. A tap on a locked tile opens the keypad ("unlock"); the right PIN unlocks every
// Locked card tile on the screen until the time set in the tile has passed or the screen goes to standby.
class LockedCard : public Component, public tessera::Plugin {
 public:
  static constexpr int MAX_TILES = 64;

  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  // Standby locks at once: the cards close by themselves, the tiles show the lock on their next tick.
  void on_standby(bool dark) override {
    if (dark) lock();
  }

  bool unlocked() const { return until_ms_ != 0 && static_cast<int32_t>(until_ms_ - millis()) > 0; }
  void unlock_for(uint32_t seconds) { until_ms_ = millis() + (seconds ? seconds : 60) * 1000u; }
  void lock() { until_ms_ = 0; }

  // A tile's PIN and time, by its index in the layout, so the keypad (a card, which gets no options) knows them.
  void remember(int tile, const std::string &pin, uint32_t seconds) {
    if (tile < 0 || tile >= MAX_TILES) return;
    pins_[tile] = pin;
    seconds_[tile] = seconds;
  }
  const std::string &pin(int tile) const {
    static const std::string none;
    return tile >= 0 && tile < MAX_TILES ? pins_[tile] : none;
  }
  uint32_t seconds(int tile) const { return tile >= 0 && tile < MAX_TILES ? seconds_[tile] : 60; }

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
  uint32_t until_ms_ = 0;
  uint32_t wait_until_ms_ = 0;
  int wrong_ = 0;
  std::string pins_[MAX_TILES];
  uint32_t seconds_[MAX_TILES] = {};
};

}  // namespace esphome::locked_card
