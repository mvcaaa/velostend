# Tulostus Bambu Lab A1:llä: eSUN PETG+HS, suutin 0,4 mm

[English](PRINT-A1.md) | [Русский](PRINT-A1.ru.md) | **Suomi**

Tulosta tiedostot kansiosta `ready-a1`: ne ovat jo alustalla oikein päin, joten niitä ei tarvitse kääntää.
Asento, tuet, aika ja materiaalin kulutus on tarkistettu viipaloimalla PrusaSlicerissa A1:tä vastaavilla asetuksilla.
Itse tulostimella näitä tiedostoja ei ole vielä tulostettu, joten Bambu Studion näyttämä aika poikkeaa hieman.

## Bambu Studion asetukset

| Asetus | Arvo |
|---|---|
| Tulostin | Bambu Lab A1, 0.4 nozzle |
| Tulostuslevy (Plate type) | Textured PEI Plate |
| Filamentti | Generic PETG |
| Suuttimen lämpötila | 250 °C (eSUN sallii 220-260) |
| Alustan lämpötila | 75 °C (eSUN 75-90, Bambu PETG:lle 60-80) |
| Profiili | 0.20mm Standard |
| Wall loops | 4 |
| Sparse infill density / pattern | 40% / Gyroid |
| Top / Bottom shell layers | 5 / 5 |
| Support | vain osille 01, 02 ja 03: Enable support + On build plate only |
| Nopeudet, jäähdytys, virtaus | älä muuta |

Filamentti kestää jopa 300 mm/s nopeuden, mutta tässä lujuus on tärkeämpää, joten tavallinen PETG-profiili riittää.

## Tulostusjärjestys

| Ajo | Osat | Tuet | Aika | Filamentti |
|---|---|---|---|---|
| 1. Koe | 07_arm_65mm, 06_gear_11T | ei | noin 0,5 h | 8 g |
| 2 | 04_insert_ic4, 05_gear_40T, 08_mount_ic4 | ei | noin 4 h | 80 g |
| 3 | 03_knob_cup | kyllä | noin 2 h | 45 g |
| 4 | 01_body_left | kyllä | noin 3,5 h | 70 g |
| 5 | 02_body_right | kyllä | noin 4 h | 73 g |

Yhteensä noin 14 tuntia ja 280 g, yksi kela riittää hyvin.

## Ennen ensimmäistä tulostusta

1. Kokoa tulostin ja tee sen ehdottama kalibrointi.
2. Pese levy lämpimällä vedellä ja tipalla astianpesuainetta, kuivaa se äläkä koske tulostuspintaan sormin.
3. Tulosta ajo 1. M5-ruuvin pitää mahtua varren reikään, eivätkä kerrokset saa irrota toisistaan, kun taivutat osaa käsin.
4. Jos kaikki on kunnossa, tulosta loput järjestyksessä.

Irrota osat vasta, kun levy on jäähtynyt. PETG tarttuu kuumaan levyyn lujasti.

## Jos jokin menee vikaan

| Mitä näkyy | Mitä tehdä |
|---|---|
| Ohuita säikeitä, kuplia, rätinää tulostuksen aikana | Filamentti on imenyt kosteutta: kuivaa 8 tuntia 65-70 °C:ssa |
| Osan kulma irtoaa alustasta | Pese levy, alusta 80 °C, ota käyttöön 5 mm:n Brim |
| Kerrokset irtoavat helposti toisistaan | Suutin 255-260 °C, poista veto |
| Laakeri tai pultti ei mahdu | Älä paina väkisin. Lähetä kuva ja mitta, niin korjaamme tiedoston |

Älä käytä näihin osiin PLA:ta: vieressä on lämpenevä moottori, ja kuormitus on jatkuva.

Lähteet: [eSUN PETG-HS](https://www.spoolscout.com/data-sheets/esun/petg-petg-hs),
[Bambun materiaalitaulukko](https://wiki.bambulab.com/en/general/filament-guide-material-table),
[SmartSpin2k:n suositukset](https://github.com/doudar/SS2k-Hardware).
