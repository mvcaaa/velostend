#pragma once

// M5Stack ATOM Lite: one RGB LED (SK6812, GPIO 27). Not part of upstream TrainerBridge.
// While searching it blinks dim blue / off, asleep it gives a short dim flash every few seconds;
// in every other state it is lit steadily. An LED that stays dark means "no power".

#include <Arduino.h>

struct AtomColor {
  uint8_t r, g, b;
  bool operator==(const AtomColor &o) const { return r == o.r && g == o.g && b == o.b; }
};

namespace AtomLed {
static constexpr AtomColor WHITE       = {10, 10, 10};  // starting up
static constexpr AtomColor BLUE        = {0, 0, 22};    // found the bike, connecting
static constexpr AtomColor BLUE_DIM    = {0, 0, 4};     // searching (blinks with OFF)
static constexpr AtomColor OFF         = {0, 0, 0};
static constexpr AtomColor YELLOW      = {17, 10, 0};   // bike connected, waiting for the watch
static constexpr AtomColor GREEN       = {0, 18, 0};    // bike and at least one watch/app connected
static constexpr AtomColor MAGENTA     = {19, 0, 19};   // button accepted: bike forgotten
static constexpr unsigned long BLINK_MS = 500;
static constexpr unsigned long SLEEP_PERIOD_MS = 6000;
static constexpr unsigned long SLEEP_FLASH_MS = 100;

// Pure state -> colour mapping (covered by the host tests).
inline AtomColor pick(bool confirming, bool bikeConnected, bool connecting, unsigned clients, unsigned long now)
{
  if (confirming) return MAGENTA;
  if (bikeConnected) return clients > 0 ? GREEN : YELLOW;
  if (connecting) return BLUE;
  return (now / BLINK_MS) % 2 == 0 ? BLUE_DIM : OFF;
}

// Asleep: a short flash. Dark while connecting, because that blocks the loop.
inline AtomColor pickAsleep(bool confirming, bool connecting, unsigned long now)
{
  if (confirming) return MAGENTA;
  return !connecting && now % SLEEP_PERIOD_MS < SLEEP_FLASH_MS ? BLUE_DIM : OFF;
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
