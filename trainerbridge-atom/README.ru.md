# TrainerBridge для M5Stack ATOM Lite

[English](README.md) | **Русский** | [Suomi](README.fi.md)

Изменённая 2026-12-29 версия [TrainerBridge](https://github.com/antomanc/TrainerBridge) v0.2.0
(© 2026 Antonio Mancini, GPL-3.0, см. `LICENSE`).
Установка: https://mvcaaa.github.io/velostend/trainerbridge-atom/?lang=ru

Отличия от v0.2.0:
- `AtomLed.h`: состояние показывает RGB-лампочка (GPIO 27), при поиске велосипеда она мигает тускло-синим, во сне коротко вспыхивает раз в 6 секунд, в остальных состояниях горит ровно.
- Кнопка на GPIO 39 вместо GPIO 0.
- `WheelControlPoint.h`: контрольные точки 0x2A66 и 0x2A55 (Set Cumulative Value). Без 0x2A66 часы Fenix 7,
  по [наблюдению другого проекта](https://github.com/Pilleo/CyclingPowerESP32Garmin), не берут скорость от датчика мощности.
- Сон: 10 минут без педалирования, и плата разрывает связь с велосипедом и часами и реже ищет велосипед (`SLEEP_*` в `Config.h`).
  Найденный велосипед сначала проверяется: если педали стоят, плата отключается и спит дальше.
- Остальной обмен по Bluetooth не менялся.

Тесты: `bash tests/run.sh`.

Сборка: `python3 build.py TrainerBridge out`. Папка из `TB_BUILD` (по умолчанию `/tmp/bld`) должна содержать
распакованные `x_esp32-core-3.3.12` и `x_esp32-libs-3.3.12` (релиз arduino-esp32 3.3.12),
`gcc/xtensa-esp-elf` (crosstool-NG esp-14.2.0_20260121) и `nimble` (NimBLE-Arduino 2.5.1); нужен `pip install esptool`.
Можно собрать и в Arduino IDE: плата ESP32 Dev Module, ядро 3.3.12, NimBLE-Arduino 2.5.1.
