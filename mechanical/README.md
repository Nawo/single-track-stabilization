# Mechanical design

All parts were designed in Autodesk Fusion 360 and printed in PLA on a Creality Ender 3 V2
(0.2 mm layers, 15–30 % infill, 200 °C / 60 °C).

| Folder | Format | Opens in |
|---|---|---|
| [`fusion/`](fusion) | `.f3d` / `.f3z` – original, with full parametric history | Fusion 360 (free personal licence is enough) |
| [`step/`](step) | STEP – exact solid geometry, no feature history | FreeCAD, Onshape, SolidWorks, KiCad 3D viewer… |
| [`stl/`](stl) | STL – meshes, one file per body | any slicer (PrusaSlicer, Cura, Bambu Studio, OrcaSlicer) |

| Design | Content |
|---|---|
| `platform_assembly.f3z` | common platform (frame, wheels, steering) + references to both stabilizers |
| `gyroscope.f3d` | gimbal with two counter-rotating flywheels (A2212 motors) tilted by an MG995 servo |
| `reaction_wheel.f3d` | reaction wheel on the Nidec 24H motor (weighted with 12 × M4 bolts) |

## Working without Fusion 360

`.f3d` is a closed Autodesk format – no free CAD can open it. Use the **STEP** files:

- **FreeCAD** (free, offline): *File → Open → \*.step*. You get solid bodies you can modify with
  Part/PartDesign operations (pockets, pads, fillets on top of the imported body), but the original sketches
  and feature tree are not there.
- **Onshape** (free plan, browser): *Import* the STEP into a public document – others can then copy it and edit.

Contributions that **rebuild parts parametrically** in an open tool (FreeCAD, or code-CAD such as
build123d / CadQuery) are very welcome – the reaction wheel is a good first candidate (diameter, mass and
number of bolts as parameters). See the [roadmap](../docs/roadmap.md).

## Regenerating STEP/STL from the originals

Run the Fusion script [`tools/export_to_open_formats`](tools/export_to_open_formats) (Utilities → Scripts and
Add-Ins → + → select the folder → Run). It exports every design from `fusion/` to `step/` and `stl/`.

Manual alternative: open the design → *File → Export…* → STEP; for STL right-click a body → *Save as Mesh*.
