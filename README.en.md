# HaldCLUT FilmN Presets

Русская версия: [README.md](./README.md)

A collection of Hald CLUT (Color Look-Up Table) profiles that emulate the color response of various film stocks. The color profiles are tuned to work out of the box: no exposure compensation is needed to bring the midtones back into place.

## Structure

Profiles are organized as `<type>/<manufacturer>/<ISO>/<direction>/<name>.png`.

25 files in total: 19 black & white (level 12, 1728×1728) and 6 color (five at level 12 and Ektar 100 at level 16, 4096×4096).

Direction folders are in English: `Portrait`, `Landscape`, `Universal`. Push/pull variants of the same stock stay together in that stock's direction folder. Black & white films, being mostly universal, are all placed in `Universal`.

- `Black and White/` — monochrome profiles;
- `Color/` — color profiles.

The one remaining `push +1` variant is marked with the stop count in its name (relative to the stock's box ISO).

## Presets

### Black and White

- **Fuji** — Neopan 1600 (ISO 1600), Neopan 1600 (ISO 800, pull -1), Neopan 1600 (ISO 3200, push +1), Neopan Acros 100 (ISO 100), Neopan Acros 100 (ISO 50, pull -1), Neopan Acros 100 (ISO 200, push +1), Neopan Acros 100 (ISO 400, push +2)
- **Ilford** — HP5 400 (ISO 400), HP5 400 (ISO 200, pull -1), HP5 400 (ISO 800, push +1), HP5 400 (ISO 1600, push +2), Delta 3200 (ISO 3200), Delta 3200 (ISO 1600, pull -1)
- **Kodak** — Tri-X 400 (ISO 400), Tri-X 400 (ISO 200, pull -1), Tri-X 400 (ISO 800, push +1), Tri-X 400 (ISO 1600, push +2), TMAX 3200 (ISO 3200), TMAX 3200 (ISO 1600, pull -1)

### Color

- **Fuji** — Pro 400H (ISO 400)
- **Kodak** — Portra 400 (ISO 400), Portra 400 (ISO 800, push +1), Portra 160 (ISO 160), Gold 200 (ISO 200), Ektar 100 (ISO 100)

## Directions

- **Portrait** — Portra 160, Portra 400 (both variants), Fuji Pro 400H.
- **Landscape** — Kodak Ektar 100.
- **Universal** — Kodak Gold 200 and all black & white films.

## About the color profiles

The source HaldCLUTs lifted midtones by roughly 0.4 EV (input 128 became output 156–158), which forced an exposure correction that shifted the colors. In the six remaining color profiles this correction is baked into the CLUT itself:

- neutral gray 128 in gives about 128 out;
- the color character of each stock is preserved — Portra's warm skin tones, Pro 400H's cool shadows, Ektar's saturation, Gold 200's golden balance;
- a very gentle contrast boost (+6% around mid gray), without crushed shadows;
- saturated colors do not clip: the correction is baked into the CLUT itself, without scaling output channels.

A HaldCLUT only encodes a global color/tonal curve: it contains no grain, halation, or exposure-dependent response. Treat the profiles as "film-like" rather than an exact match to a real stock.

All 25 profiles were calibrated on a 16-image test set: the midtone exposure shift is minimized while each emulsion's contrast and character are preserved. The B&W profiles output strictly neutral gray (R=G=B); push variants stay more contrasty than the base ones, pull variants are softer.

![all-film](./screenshots/kyoto_all-film.jpg)

<a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/"><img alt="Creative Commons License" style="border-width:0" src="https://i.creativecommons.org/l/by-sa/4.0/88x31.png" /></a><br />This work is licensed under a <a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/">Creative Commons Attribution-ShareAlike 4.0 International License</a>. Upstream sources and licenses: [ATTRIBUTION.md](./ATTRIBUTION.md).

*Trademarked names that may appear in the filenames of HaldCLUT images are for informational purposes only. They serve only to inform the user which film stock a given HaldCLUT image is designed to approximate. There is no other way to convey this information except by using the trademarked name, and we consider this fair use. Neither the publisher nor the authors are affiliated with or endorsed by the companies that own the trademarks.*

## Installation in ART & RawTherapee

![1-screenshot](./screenshots/1s.png)
![2-screenshot](./screenshots/2s.png)
![3-screenshot](./screenshots/3s.png)
