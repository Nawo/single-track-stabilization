# Thesis: *Metody stabilizacji pojazdów jednośladowych*

*Methods of stabilizing a single-track vehicle*, BSc (inż.) thesis, Poznan University of Technology,
Faculty of Automatic Control, Robotics and Electrical Engineering, 2025. Written in Polish.

📄 **[PDF](metody-stabilizacji-pojazdow-jednosladowych.pdf)** (57 pages; images compressed to 300 dpi; the
full-resolution build is attached to the `thesis-2025` GitHub release).

Corrections that came after the defence are in [docs/lessons-learned](../docs/lessons-learned.md) (errata section),
not in the text, so that the text stays what was defended.

## Building

```bash
cd thesis
latexmk -pdf main.tex     # pdflatex + biber, TeX Live 2023 or newer
```

or let GitHub Actions do it (`.github/workflows/thesis.yml`) – every push that touches `thesis/` builds the PDF
as a workflow artifact.

Changes against the defended sources (no change to the content):

- the title page no longer uses `tabular` inside `\title` (newer LaTeX upper-cases its column spec there and
  stops with *Illegal pream-token*),
- `listings` got a `literate` table for Polish letters in code comments (otherwise *Invalid UTF-8 byte sequence*),
- location and camera metadata were stripped from all photos.

## Third-party material

The CC BY 4.0 licence covers the author's own text, photos, drawings and plots. It does **not** cover:

- product photos of the modules in `figures/` (`esp32.jpg`, `mpu6050.jpg`, `INA226.jpg`, `MP1584.jpeg`,
  `nidec24h.png`, `bldc.jpg`, `esc30a.jpg`, `mg995.jpg`, `bateria.jpg`) – rights belong to their owners,
- the logo and signet of Poznan University of Technology in `wit/` – trademarks of the university,
- the document class `ppfcmthesis.cls` – thesis template by Dawid Weiss & Marta Szachniuk (PUT), distributed
  under its original terms.
