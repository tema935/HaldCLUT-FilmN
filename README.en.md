# HaldCLUT FilmN Presets

Русская версия: [README.md](./README.md)

A collection of Hald CLUT (Color Look-Up Table) profiles that emulate the color response of various film stocks. The color profiles are tuned to work out of the box: no exposure compensation is needed to bring the midtones back into place.

## Structure

Profiles are organized as `<type>/<manufacturer>/<ISO>/<direction>/<name>.png`.

23 files in total: 19 black & white (level 12, 1728×1728) and 4 color (level 16, 4096×4096).

Direction folders are in English: `Portrait`, `Landscape`, `Universal`. Push/pull variants of the same stock stay together in that stock's direction folder. Black & white films, being mostly universal, are all placed in `Universal`.

- `Black and White/` — monochrome profiles;
- `Color/` — color profiles.

There are no color push/pull variants left: they were nearly indistinguishable from the base profiles and were dropped. The black & white push/pull variants are unchanged.

## Presets

### Black and White

- **Fuji** — Neopan 1600 (ISO 1600), Neopan 1600 (ISO 800, pull -1), Neopan 1600 (ISO 3200, push +1), Neopan Acros 100 (ISO 100), Neopan Acros 100 (ISO 50, pull -1), Neopan Acros 100 (ISO 200, push +1), Neopan Acros 100 (ISO 400, push +2)
- **Ilford** — HP5 400 (ISO 400), HP5 400 (ISO 200, pull -1), HP5 400 (ISO 800, push +1), HP5 400 (ISO 1600, push +2), Delta 3200 (ISO 3200), Delta 3200 (ISO 1600, pull -1)
- **Kodak** — Tri-X 400 (ISO 400), Tri-X 400 (ISO 200, pull -1), Tri-X 400 (ISO 800, push +1), Tri-X 400 (ISO 1600, push +2), TMAX 3200 (ISO 3200), TMAX 3200 (ISO 1600, pull -1)

### Color

- **Fuji** — Pro 400H (ISO 400)
- **Kodak** — Portra 400 (ISO 400), Gold 200 (ISO 200), Ektar 100 (ISO 100)

## Directions

- **Portrait** — Portra 400, Fuji Pro 400H.
- **Landscape** — Kodak Ektar 100.
- **Universal** — Kodak Gold 200 and all black & white films.

## About the color profiles

All four color CLUTs were rebuilt from scratch with a single, universal model:

- no exposure correction is needed: black 0 and white 255 stay clean in every profile; Portra 400 and Ektar 100 keep mid gray strictly neutral (128 → 128), while Gold 200 and Pro 400H apply an intentional warm/cool bias in the midtones — that is their character;
- a gentle S-curve for contrast (no crushed shadows, natural highlight rolloff), from 0.24 for Pro 400H to 0.52 for Ektar 100;
- near-natural saturation: pure colors no longer turn neon (Ektar) or wash out to lavender/turquoise (Portra, Gold 200);
- film-family character comes from a channel-gain matrix with unit row sums plus a tonal tint: **Gold 200 now really gilds** — a warm midtone bias (~+7/−7 levels) and stronger warm channel gains; **Pro 400H** is cool with a greenish cast in midtones and shadows; Portra 400 stays neutral with warm skin; Ektar = high contrast and saturation. The tint always vanishes at pure black and white.

Portra 160 and Portra 400 push +1 were removed: measured against Portra 400 they differed by only ~3 and ~4.5 levels on average, i.e. they looked almost identical, and the race for universality left too little individuality. The four remaining profiles have distinct characters.

A HaldCLUT only encodes a global color/tonal curve: it contains no grain, halation, or exposure-dependent response. Treat the profiles as "film-like" rather than an exact match to a real stock.

The color profiles were validated on the 16-image RAW test set using `rawtherapee-cli`: the cast on neutral areas and the over-saturation are gone. The B&W profiles were left untouched: they output strictly neutral gray (R=G=B); push variants stay more contrasty than the base ones, pull variants are softer. The color CLUT generator is in `tools/gen_clut.c`.

![all-film](./screenshots/kyoto_all-film.jpg)

<a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/"><img alt="Creative Commons License" style="border-width:0" src="https://i.creativecommons.org/l/by-sa/4.0/88x31.png" /></a><br />This work is licensed under a <a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/">Creative Commons Attribution-ShareAlike 4.0 International License</a>. Upstream sources and licenses: [ATTRIBUTION.md](./ATTRIBUTION.md).

*Trademarked names that may appear in the filenames of HaldCLUT images are for informational purposes only. They serve only to inform the user which film stock a given HaldCLUT image is designed to approximate. There is no other way to convey this information except by using the trademarked name, and we consider this fair use. Neither the publisher nor the authors are affiliated with or endorsed by the companies that own the trademarks.*

## Installation in ART & RawTherapee

![1-screenshot](./screenshots/1s.png)
![2-screenshot](./screenshots/2s.png)
![3-screenshot](./screenshots/3s.png)
