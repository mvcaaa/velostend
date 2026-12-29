# Printing on the Bambu Lab A1: eSUN PETG+HS, 0.4 mm nozzle

**English** | [Русский](PRINT-A1.ru.md) | [Suomi](PRINT-A1.fi.md)

Print the files from the `ready-a1` folder: they already lie on the bed the right way round, so do not rotate them.
Orientation, supports, time and filament use were checked by slicing in PrusaSlicer with settings close to the A1.
These files have not been printed on the printer itself yet, so the time in Bambu Studio will differ slightly.

## Settings in Bambu Studio

| Setting | Value |
|---|---|
| Printer | Bambu Lab A1, 0.4 nozzle |
| Plate type | Textured PEI Plate |
| Filament | Generic PETG |
| Nozzle temperature | 250 °C (eSUN allows 220-260) |
| Bed temperature | 75 °C (eSUN 75-90, Bambu for PETG 60-80) |
| Profile | 0.20mm Standard |
| Wall loops | 4 |
| Sparse infill density / pattern | 40% / Gyroid |
| Top / Bottom shell layers | 5 / 5 |
| Support | parts 01, 02 and 03 only: Enable support + On build plate only |
| Speeds, cooling, flow | leave as they are |

The filament is rated for up to 300 mm/s, but strength matters more here, so the normal PETG profile is enough.

## Print order

| Run | Parts | Supports | Time | Filament |
|---|---|---|---|---|
| 1. Test | 07_arm_65mm, 06_gear_11T | no | about 0.5 h | 8 g |
| 2 | 04_insert_ic4, 05_gear_40T, 08_mount_ic4 | no | about 4 h | 80 g |
| 3 | 03_knob_cup | yes | about 2 h | 45 g |
| 4 | 01_body_left | yes | about 3.5 h | 70 g |
| 5 | 02_body_right | yes | about 4 h | 73 g |

About 14 hours and 280 g in total; one spool is more than enough.

## Before the first print

1. Assemble the printer and run the calibration it offers.
2. Wash the plate with warm water and a drop of dish soap, dry it, and keep your fingers off the print side.
3. Print run 1. The M5 screw should fit into the hole in the arm, and the layers should not split when you bend the part by hand.
4. If all is well, print the rest in order.

Remove the parts once the plate has cooled down. PETG sticks firmly to a hot plate.

## If something goes wrong

| What you see | What to do |
|---|---|
| Thin strings, bubbles, crackling while printing | The filament has absorbed moisture: dry it for 8 hours at 65-70 °C |
| A corner of the part lifts off the bed | Wash the plate, set the bed to 80 °C, enable a 5 mm Brim |
| Layers split easily | Nozzle at 255-260 °C, remove draughts |
| A bearing or bolt does not fit | Do not force it. Send a photo and the size, and we will fix the file |

Do not use PLA for these parts: there is a motor next to them that heats up, and the load is constant.

Sources: [eSUN PETG-HS](https://www.spoolscout.com/data-sheets/esun/petg-petg-hs),
[Bambu material table](https://wiki.bambulab.com/en/general/filament-guide-material-table),
[SmartSpin2k recommendations](https://github.com/doudar/SS2k-Hardware).
