# SmartSpin2k V2 Direct Mount for the Schwinn 800IC / IC4

**English** | [Русский](README.ru.md) | [Suomi](README.fi.md)

Source: https://github.com/doudar/SS2k-Hardware, commit a7d0380dad5f4200708c13775b45c8725768b99d.
Licence: CERN-OHL-P v2 (LICENSE.txt). The original files are unchanged, only renamed.

**For the Bambu Lab A1:** ready-to-print files are in the `ready-a1` folder, settings are in [PRINT-A1.md](PRINT-A1.md).
In `ready-a1` the parts are rotated so that the right side faces the bed; their shape is unchanged.

Printing: PETG, 4 walls, 40% infill, 0.2 mm layers.
Supports from the build plate only: the authors specify them for 01 and 02, and they are worth enabling for 03 because of the recess underneath.
Bambu Studio opens the STEP files (03 and 08) directly.

The brake check needs parts 01-05, 07, 08 and the fasteners. Part 06 goes on the motor.
Print only one arm (07). Start with 65 mm; 70 mm is the fallback.
The mount sits on the corner of the post, and the arm runs from it to the body at an angle. According to the version 2 drawings,
the distance the arm covers from the corner of the post to the knob axis (perpendicular to the axis) is:
79.4 mm + (length - 6 mm) * cos(tilt). For 65 mm that is at most 138 mm, for 70 mm at most 143 mm.
The mount slides up and down the post, which is how you set the tilt.

The version 2 board files (Gerber and drill) are in `pcb-gerbers`.
