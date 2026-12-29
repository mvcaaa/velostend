# TrainerBridge M5Stack ATOM Litelle

[English](README.md) | [Русский](README.ru.md) | **Suomi**

[TrainerBridge](https://github.com/antomanc/TrainerBridge) v0.2.0:n versio, jota on muokattu 2026-12-29
(© 2026 Antonio Mancini, GPL-3.0, katso `LICENSE`).
Asennus: https://mvcaaa.github.io/velostend/trainerbridge-atom/?lang=fi

Erot versioon v0.2.0:
- `AtomLed.h`: RGB-merkkivalo (GPIO 27) näyttää tilan. Se vilkkuu himmeän sinisenä pyörää etsiessään, välähtää lepotilassa lyhyesti 6 sekunnin välein ja palaa muissa tiloissa tasaisesti.
- Painike on GPIO 39:ssä eikä GPIO 0:ssa.
- `WheelControlPoint.h`: ohjauspisteet 0x2A66 ja 0x2A55 (Set Cumulative Value). Ilman 0x2A66:ta Fenix 7 -kellot
  eivät ota nopeutta tehoanturista [toisen projektin havainnon](https://github.com/Pilleo/CyclingPowerESP32Garmin) mukaan.
- Lepotila: kun 10 minuuttiin ei ole poljettu, laite katkaisee yhteyden pyörään ja kelloon ja etsii pyörää harvemmin (`SLEEP_*` tiedostossa `Config.h`).
  Löytynyt pyörä tarkistetaan ensin: jos polkimet eivät pyöri, laite katkaisee yhteyden ja palaa lepotilaan.
- Muu Bluetooth-liikenne on ennallaan.

Testit: `bash tests/run.sh`.

Kääntäminen: `python3 build.py TrainerBridge out`. Kansiossa, jonka `TB_BUILD` osoittaa (oletus `/tmp/bld`), on oltava
puretut `x_esp32-core-3.3.12` ja `x_esp32-libs-3.3.12` (arduino-esp32:n julkaisu 3.3.12),
`gcc/xtensa-esp-elf` (crosstool-NG esp-14.2.0_20260121) ja `nimble` (NimBLE-Arduino 2.5.1); lisäksi tarvitaan `pip install esptool`.
Kääntäminen onnistuu myös Arduino IDE:llä: kortti ESP32 Dev Module, ydin 3.3.12, NimBLE-Arduino 2.5.1.
