# TrainerBridge for M5Stack ATOM Lite

**English** | [Русский](README.ru.md) | [Suomi](README.fi.md)

A version of [TrainerBridge](https://github.com/antomanc/TrainerBridge) v0.2.0, modified on 2026-12-29
(© 2026 Antonio Mancini, GPL-3.0, see `LICENSE`).
Install: https://mvcaaa.github.io/velostend/trainerbridge-atom/

Differences from v0.2.0:
- `AtomLed.h`: the RGB LED (GPIO 27) shows the state. It blinks dim blue while searching for the bike, flashes briefly every 6 seconds when asleep, and stays steady in all other states.
- The button is on GPIO 39 instead of GPIO 0.
- `WheelControlPoint.h`: control points 0x2A66 and 0x2A55 (Set Cumulative Value). Without 0x2A66, Fenix 7 watches
  do not take speed from a power sensor, as [another project observed](https://github.com/Pilleo/CyclingPowerESP32Garmin).
- Sleep: after 10 minutes without pedalling, the board disconnects from the bike and the watch and searches for the bike less often (`SLEEP_*` in `Config.h`).
  When it finds the bike, it checks it first: if the pedals are not turning, the board disconnects and goes back to sleep.
- The rest of the Bluetooth communication is unchanged.

Tests: `bash tests/run.sh`.

Build: `python3 build.py TrainerBridge out`. The folder given in `TB_BUILD` (`/tmp/bld` by default) must contain
the unpacked `x_esp32-core-3.3.12` and `x_esp32-libs-3.3.12` (arduino-esp32 release 3.3.12),
`gcc/xtensa-esp-elf` (crosstool-NG esp-14.2.0_20260121) and `nimble` (NimBLE-Arduino 2.5.1); `pip install esptool` is also needed.
It can also be built in the Arduino IDE: board ESP32 Dev Module, core 3.3.12, NimBLE-Arduino 2.5.1.
