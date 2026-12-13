"""Fusion 360 script: export the original .f3d/.f3z designs to open formats.

  mechanical/fusion/*.f3d|*.f3z  ->  mechanical/step/<design>.step       (whole design, any CAD)
                                 ->  mechanical/stl/<design>/<body>.stl  (one file per body, for printing)

How to run: Fusion 360 -> Utilities -> ADD-INS -> Scripts and Add-Ins -> "+" (My Scripts)
-> pick this folder -> Run. The designs are opened as new (unsaved) documents and closed
again without saving, nothing is uploaded or changed in your cloud projects.
"""
import os
import re
import traceback

import adsk.core
import adsk.fusion

HERE = os.path.dirname(os.path.abspath(__file__))
MECH = os.path.abspath(os.path.join(HERE, "..", ".."))
SRC = os.path.join(MECH, "fusion")
STEP_DIR = os.path.join(MECH, "step")
STL_DIR = os.path.join(MECH, "stl")


def safe(name):
    return re.sub(r"[^A-Za-z0-9._-]+", "_", name).strip("_") or "body"


def run(context):
    app = adsk.core.Application.get()
    ui = app.userInterface
    report = []
    try:
        os.makedirs(STEP_DIR, exist_ok=True)
        os.makedirs(STL_DIR, exist_ok=True)
        files = sorted(f for f in os.listdir(SRC) if f.lower().endswith((".f3d", ".f3z")))
        for fname in files:
            base = os.path.splitext(fname)[0]
            opts = app.importManager.createFusionArchiveImportOptions(os.path.join(SRC, fname))
            doc = app.importManager.importToNewDocument(opts)
            try:
                design = adsk.fusion.Design.cast(app.activeProduct)
                em = design.exportManager

                step_path = os.path.join(STEP_DIR, base + ".step")
                em.execute(em.createSTEPExportOptions(step_path, design.rootComponent))

                out_dir = os.path.join(STL_DIR, base)
                os.makedirs(out_dir, exist_ok=True)
                n = 0
                used = set()
                for comp in design.allComponents:
                    for body in comp.bRepBodies:
                        if not body.isSolid:
                            continue
                        stem = safe(body.name) if comp == design.rootComponent else safe(comp.name + "__" + body.name)
                        while stem in used:
                            stem += "_"
                        used.add(stem)
                        stl = em.createSTLExportOptions(body, os.path.join(out_dir, stem + ".stl"))
                        stl.meshRefinement = adsk.fusion.MeshRefinementSettings.MeshRefinementHigh
                        stl.isBinaryFormat = True
                        em.execute(stl)
                        n += 1
                report.append(f"{fname}: STEP + {n} STL")
            finally:
                doc.close(False)
        ui.messageBox("Export finished:\n\n" + "\n".join(report))
    except Exception:
        ui.messageBox("Export failed:\n" + "\n".join(report) + "\n\n" + traceback.format_exc())
