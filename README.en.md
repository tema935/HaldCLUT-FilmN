# HaldCLUT FilmN Presets

Русская версия: [README.md](./README.md)

A collection of Hald CLUT (Color Look-Up Table) profiles that emulate the color response of various film stocks.

## Structure

Profiles are organized as `<type>/<manufacturer>/<ISO>/<direction>/<name>.png` (for `Minolta/`: `<ISO>/<direction>/<name>.png`). Most files are level 12 (1728×1728); a few authored profiles below are level 16 (4096×4096).

Direction folders are in English: `Portrait`, `Landscape`, `Architecture`, `Universal`. Push/pull variants of the same stock stay together in that stock's direction folder. Black & white films, being mostly universal, are all placed in `Universal`.

- `Black and White/` — monochrome profiles;
- `Color/` — color profiles;
- `Minolta/` — a separate folder for Konica Minolta (neither color nor B&W).

Push/pull variants are preserved; the number of stops is added to the name: `push +1`, `push +2`, `pull -1` (relative to the stock's box ISO).

## Presets

### Black and White

- **Fuji** — Neopan 1600 (ISO 1600), Neopan 1600 (ISO 800, pull -1), Neopan 1600 (ISO 3200, push +1), Neopan Acros 100 (ISO 100), Neopan Acros 100 (ISO 50, pull -1), Neopan Acros 100 (ISO 200, push +1), Neopan Acros 100 (ISO 400, push +2)
- **Ilford** — HP5 400 (ISO 400), HP5 400 (ISO 200, pull -1), HP5 400 (ISO 800, push +1), HP5 400 (ISO 1600, push +2), Delta 3200 (ISO 3200), Delta 3200 (ISO 1600, pull -1)
- **Kodak** — Tri-X 400 (ISO 400), Tri-X 400 (ISO 200, pull -1), Tri-X 400 (ISO 800, push +1), Tri-X 400 (ISO 1600, push +2), TMAX 3200 (ISO 3200), TMAX 3200 (ISO 1600, pull -1)

### Color

- **Fuji** — Superia 200 (ISO 200), Pro 400H (ISO 400), Pro 400H (ISO 200, pull -1), Pro 400H (ISO 800, push +1), Pro 400H (ISO 1600, push +2), Superia 1600 (ISO 1600), Superia 1600 (ISO 800, pull -1), Superia HG 1600 (ISO 1600)
- **Kodak** — Kodachrome 25 (ISO 25), Kodachrome 64 (ISO 64), Kodachrome 200 (ISO 200), Ektar 100 (ISO 100), Ektachrome E100 GX (ISO 100), Portra 160 (ISO 160), Portra 160 (ISO 320, push +1), Portra 160 (ISO 640, push +2), Portra 400 (ISO 400), Portra 400 (ISO 200, pull -1), Portra 400 (ISO 800, push +1), Portra 400 (ISO 1600, push +2), Portra 800 (ISO 800), Portra 800 (ISO 400, pull -1), Portra 800 (ISO 1600, push +1), ColorPlus 200 (ISO 200), ColorPlus 200 (ISO 100, pull -1), ColorPlus 200 (ISO 400, push +1), ColorPlus 200 (ISO 800, push +2), Gold 200 (ISO 200), Gold 200 (ISO 100, pull -1), Gold 200 (ISO 400, push +1), Gold 200 (ISO 800, push +2), Ultramax 400 (ISO 400), Royal Gold 400 (ISO 400), Vision3 500T (ISO 500)

### Minolta

- **Konica Minolta** — Centuria 200 (ISO 200) — a hand-made profile based on the stock description (natural colors, moderate contrast, cool shadows, deep reds). Not an official LUT.
- **Konica** — Centuria Super 400 (ISO 400), Centuria PRO 400 (ISO 400) — authored level-16 profiles, see below.

## Directions

- **Portrait** — Portra 160/400/800 (all variants), Fuji Pro 400H (all variants), Konica Centuria PRO 400.
- **Landscape** — Kodachrome 25/64/200, Ektar 100, Ektachrome E100 GX, Superia 200/1600, Kodak Royal Gold 400.
- **Architecture** — Kodak Vision3 500T, Fuji Superia HG 1600, Konica Centuria Super 400.
- **Universal** — Kodak Gold 200, ColorPlus 200, Ultramax 400, Konica Minolta Centuria 200 and all black & white films.

## Canonicity check

A short check of how closely the profiles behave like the real films:

- **Technically:** all 56 files are valid HaldCLUT PNGs; most are level 12 (1728×1728), five are level 16 (4096×4096): Ektar 100 and the four legendary stocks below. No duplicate contents.
- **Black & white:** outputs are strictly neutral gray (R=G=B), as expected for monochrome emulsions.
- **Push/pull:** `push` variants have darker, more contrasty midtones; `pull` variants lift the shadows. The direction matches real developing practice.
- **Push/pull for Gold 200 and ColorPlus 200** were derived by a tonal transform from the base CLUTs (no ready-made open variants exist): `push` densifies shadows and midtones, `pull` lifts shadows and lowers saturation. These are authored "in the spirit of" developing, not profiles measured from real frames.
- **Caveats:** profiles from the RawTherapee Film Simulation collection (Pat David and others) and t3mujinpack were made by eye, not measured from real film. A HaldCLUT only encodes a global color/tonal curve — it contains no grain, halation, or exposure-dependent response.
- **What was corrected:** Kodachrome 25/64/200, Ektar 100 and Superia HG 1600 were noticeably desaturated in the source sets (0.7–0.87×) although the real stocks are vivid. Chroma was boosted and shadows deepened — now the response is ~1.04–1.17×, closer to the character of these films.
- **Other:** Portra ranges 0.85–1.17×, which is within the character of the family. The ISO 100 `pull -1` variants of Gold 200 and ColorPlus 200 were left unchanged. Treat the profiles as "film-like" rather than an exact match.
- **Konica Minolta Centuria 200** is an authored interpretation of the stock description, not a reference profile.

## Rare legendary films (level 16)

These four profiles were generated from scratch from a level-16 identity — no ready-made open HaldCLUTs exist for them. Parameters come from datasheets and reviews, i.e. a description of the stock's character rather than a measurement of a real frame:

- **Kodak Royal Gold 400** — premium consumer stock of the 1990s: warm golden balance, saturated reds/oranges/yellows, medium-high contrast, smooth highlight roll-off.
- **Kodak Vision3 500T** — ECN-2 motion picture film, 3200 K balance: wide latitude, deep low-grain shadows, smooth highlights, accurate colors; scans typically show cool shadows and warm highlights.
- **Konica Centuria Super 400** — rare Japanese color negative film: vivid but not "enhanced" colors, dense reds/greens/yellows/blues, snappy but not excessive contrast, a slight magenta cast.
- **Konica Centuria PRO 400** — professional portrait film: neutral gray balance, soft low-contrast gradation, natural skin tones, fine grain, saturated reds.

![all-film](./screenshots/kyoto_all-film.jpg)

<a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/"><img alt="Creative Commons License" style="border-width:0" src="https://i.creativecommons.org/l/by-sa/4.0/88x31.png" /></a><br />This work is licensed under a <a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/">Creative Commons Attribution-ShareAlike 4.0 International License</a>. Upstream sources and licenses: [ATTRIBUTION.md](./ATTRIBUTION.md).

*Trademarked names that may appear in the filenames of HaldCLUT images are for informational purposes only. They serve only to inform the user which film stock a given HaldCLUT image is designed to approximate. There is no other way to convey this information except by using the trademarked name, and we consider this fair use. Neither the publisher nor the authors are affiliated with or endorsed by the companies that own the trademarks.*

## Installation in ART & RawTherapee

![1-screenshot](./screenshots/1s.png)
![2-screenshot](./screenshots/2s.png)
![3-screenshot](./screenshots/3s.png)
