#pragma once

// M5Stack ATOM Lite: one RGB LED (SK6812, GPIO 27). Not part of upstream TrainerBridge.
// While the board has power the LED is never dark, so "dark" always means "no power".

#include <Arduino.h>

struct AtomColor {
  uint8_t r, g, b;
  bool operator==(const AtomColor &o) const { return r == o.r && g == o.g && b == o.b; }
};

namespace AtomLed {
static constexpr AtomColor WHITE       = {24, 24, 24};  // starting up
static constexpr AtomColor BLUE        = {0, 0, 50};    // searching (alternates with BLUE_DIM)
static constexpr AtomColor BLUE_DIM    = {0, 0, 4};
static constexpr AtomColor YELLOW      = {40, 24, 0};   // bike connected, waiting for the watch
static constexpr AtomColor GREEN       = {0, 45, 0};    // bike and at least one watch/app connected
static constexpr AtomColor MAGENTA     = {45, 0, 45};   // button accepted: bike forgotten
static constexpr unsigned long BLINK_MS = 500;

// Pure state -> colour mapping (covered by the host tests).
inline AtomColor pick(bool confirming, bool bikeConnected, bool connecting, unsigned clients, unsigned long now)
{
  if (confirming) return MAGENTA;
  if (bikeConnected) return clients > 0 ? GREEN : YELLOW;
  if (connecting) return BLUE;
  return (now / BLINK_MS) % 2 == 0 ? BLUE : BLUE_DIM;
}

// Sends the colour only when it changes.
inline void show(int8_t pin, AtomColor c)
{
  static bool written = false;
  static AtomColor last = {0, 0, 0};
  if (written && c == last) return;
  written = true;
  last = c;
  rgbLedWrite(pin, c.r, c.g, c.b);
}
}  // namespace AtomLed
