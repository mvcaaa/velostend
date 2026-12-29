# SmartSpin2k V2 Direct Mount Schwinn 800IC / IC4 -pyörään

[English](README.md) | [Русский](README.ru.md) | **Suomi**

Lähde: https://github.com/doudar/SS2k-Hardware, commit a7d0380dad5f4200708c13775b45c8725768b99d.
Lisenssi: CERN-OHL-P v2 (LICENSE.txt). Alkuperäisiä tiedostoja ei ole muutettu, ne on vain nimetty uudelleen.

**Bambu Lab A1:** tulostusvalmiit tiedostot ovat kansiossa `ready-a1`, asetukset tiedostossa [PRINT-A1.fi.md](PRINT-A1.fi.md).
Kansion `ready-a1` osat on käännetty oikea puoli tulostusalustaa vasten, muotoa ei ole muutettu.

Tulostus: PETG, 4 seinämää, täyttö 40 %, kerros 0,2 mm.
Tuet vain alustasta: tekijät määräävät ne osille 01 ja 02, ja osalle 03 ne kannattaa ottaa käyttöön pohjan syvennyksen takia.
Bambu Studio avaa STEP-tiedostot (03 ja 08) suoraan.

Jarrun tarkistukseen tarvitaan osat 01-05, 07, 08 ja kiinnitystarvikkeet. Osa 06 tulee moottoriin.
Varsia (07) tulostetaan vain yksi. Aloita 65 mm:stä, varavaihtoehto on 70 mm.
Kiinnike asettuu tolpan kulmaan, ja varsi kulkee siitä runkoon vinosti. Version 2 piirustusten mukaan varsi kattaa
tolpan kulmasta nupin akselille (kohtisuoraan akseliin nähden) etäisyyden:
79,4 mm + (pituus - 6 mm) * cos(kallistus). 65 mm:n varrella se on enintään 138 mm, 70 mm:n varrella enintään 143 mm.
Kiinnike liikkuu tolppaa pitkin ylös ja alas, ja näin säädetään kallistus.

Version 2 piirilevytiedostot (Gerber ja poraus) ovat kansiossa `pcb-gerbers`.
