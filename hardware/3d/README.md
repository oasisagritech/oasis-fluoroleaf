# FluoroLeaf: 3D-printable parts

Logger box, optics head and dark shutter. Print the optics head and shutter in matte black ASA. LED at 45 degrees, photodiode straight down behind the 685 nm filter. Check for blue leakage.

**Status:** CAD available: drafted in OpenSCAD and rendered to STL. Not sliced, printed or fit-checked.

Source: `fluoroleaf.scad` (OpenSCAD 2021.01 or later). Board and sensor sizes are nominal: measure yours and edit the source before printing.

| File | Size X × Y × Z (mm) | Solid volume, before (cm³) | Revision 3 (cm³) | Saved |
|---|---|---|---|---|
| `stl/box-base.stl` | 129.8 × 94.8 × 34.4 | 60.7 | 60.6 | 0% |
| `stl/box-lid.stl` | 129.8 × 94.8 × 5.35 | 25.9 | 25.7 | 1% |
| `stl/optics-head.stl` | 52 × 36 × 30 | 47.8 | 24.0 | 50% |
| `stl/shutter.stl` | 63 × 31.4 × 6 | 3.2 | 3.2 | 0% |
| `stl/leaf-plate.stl` | 52 × 36 × 4 | 7.2 | 7.1 | 1% |
| **All** | | 144.7 | 120.6 | 17% |

**Revision 3 (2026-12-18):** The optics head is a slim tower round the photodiode, LED and filter bores on a full-size base over the shutter slide (walls 2.4 mm or more, still light-tight); the box has soft edges, lid posts blended into the wall and gaps in the board rails; the shutter, tab and leaf plate are rounded. Hole sizes and positions, seats, fits and overall sizes are unchanged; checked with `parts_check.json` (OasisAgritech parts checker). Solid volume is the plastic in a fully solid part; real prints use less with infill.

## Printing

- Stage 1, bench and demo: PLA+, indoors only. It softens at about 55–60 °C: never outdoors or in a barn, and never left in a parked vehicle or closed trunk in a warm climate.
- Stage 2, field trial, once the geometry is settled: ASA for sun and barns, or PETG for shade. Set `material_profile` to `ASA_FIELD` or `PETG_FIELD` and export again; the STL files are `PLA_BENCH`.
- Guide: https://oasisagritech.org/designs/print-guide/

3D view: https://oasisagritech.org/designs/fluoroleaf/

Licence: CERN-OHL-P-2.0 (hardware).
