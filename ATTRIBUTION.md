# Attribution and licensing

This file documents the origin of the HaldCLUT assets in this repository and the licenses that apply to them. The whole collection is distributed under **CC BY-SA 4.0**; where an upstream source uses a different license, its notice is reproduced below.

## Sources

### RawTherapee Film Simulation Collection

- License: **Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0)**
- Authors: Pat David, Pavlov Dmitry, Michael Ezra
- Upstream: <https://www.rawpedia.org/film_simulation> (archive: <https://rawpedia.rawtherapee.com/Film_Simulation>), mirror used: <https://github.com/cedeber/hald-clut/tree/master/HaldCLUT/Film%20Simulation>
- Assets used: black & white profiles (Ilford, Kodak, Fuji Neopan 1600 and Neopan Acros 100). Portra 160/400 and Ektar 100 were used as the basis for earlier color versions; the current color CLUTs are generated from scratch (see below).
- Changes: files renamed, reorganized into `type/manufacturer/ISO/direction` folders; push/pull stop counts added to filenames; tonal/color corrections applied (see below); tonal push/pull variants derived from base profiles.

### t3mujinpack

- License: **MIT**, Copyright (c) 2017 João Almeida
- Upstream: <https://github.com/t3mujinpack/t3mujinpack>
- Assets used: base CLUT for earlier versions of Kodak Gold 200; the current color CLUT is generated from scratch.
- Changes: renamed and reorganized; exposure normalized by resampling along the input axis (see below).

### Profiles authored in this repository

- The generated push/pull variants for Neopan Acros 100 are tonal transforms of the base profile.
- The four color profiles (Portra 400, Gold 200, Pro 400H, Ektar 100) are now generated from scratch by `tools/gen_clut.c` at level 16: a row-sum-preserving channel-gain matrix, a gentle S-curve on luminance, soft chroma compression and a tiny tonal tint. Neutral gray maps to itself (0 → 0, 128 → 128, 255 → 255), with no cast or clipping in extremes. Earlier versions were tonal/color transforms of the upstream CLUTs listed above. Portra 160 and Portra 400 push +1 were dropped as near-duplicates of Portra 400.
- License of these contributions: **CC BY-SA 4.0**.

## Derived-work statement

All redistributed CLUT pixels are either unmodified upstream files, or re-encodings of upstream files after global tonal/color transforms (including the input-axis resampling used to normalize exposure), or newly generated look-up tables. No grain, halation or camera-specific data is included. Because the RawTherapee collection is CC BY-SA 4.0, the collection as a whole is distributed under CC BY-SA 4.0; the MIT-licensed assets remain under MIT with the notice reproduced below.

## MIT license (t3mujinpack assets)

MIT License

Copyright (c) 2017 João Almeida

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

## Trademarks

Trademarked names appearing in filenames (Kodak, Fujifilm, Ilford, etc.) are used for informational purposes only, to indicate which film stock a given HaldCLUT is intended to approximate. There is no other practical way to convey this information, and this constitutes nominative fair use. The authors and publisher are not affiliated with, endorsed by, or sponsored by the trademark owners.
