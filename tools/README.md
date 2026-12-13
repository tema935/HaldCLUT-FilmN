# Color CLUT generator

`gen_clut.c` rebuilds the four color HaldCLUTs (level 16, 4096×4096) from a
single universal model. It writes a PPM to stdout; convert it to an optimized
PNG with ImageMagick:

```sh
gcc -O2 -o gen_clut gen_clut.c -lm
./gen_clut Ektar100 > ektar.ppm
magick -depth 8 ektar.ppm -define png:compression-level=9 "Kodak Ektar 100.png"
```

Stock names: `Portra400`, `Gold200`, `Ektar100`, `Pro400H`.
`Portra160` and `Portra400p1` were dropped as near-duplicates of Portra 400.

## Model

For each 8-bit input RGB triple:

1. A channel-gain matrix with unit row sums (`dR`, `dG`, `dB` in the table).
   Because rows sum to 1, neutral gray is unaffected — this is where the
   Kodak/Fuji family character lives without producing a color cast.
2. A gentle S-curve on Rec.709 luminance: `t(y) = y + k·y(1−y)(2y−1)`. It is
   exactly 0 at black, 1 at white and 0.5 at mid gray, so no exposure
   correction is needed; `k` sets the contrast (0.24 … 0.52).
3. Saturation `sat` with soft chroma compression `comp`, so primaries stay
   natural instead of clipping to neon or washing out to pastel.
4. Two luminance-dependent tints (8-bit levels), both vanishing at true black
   and white: `warm` gives warm highlights / cool shadows and is zero at mid
   gray; `mid` is a plateau bias across the midtones — this is what makes
   Gold 200 actually golden and Pro 400H cool. `gfac` adds the green-cyan
   share typical of Fuji.

| Stock | k | sat | comp | dR | dG | dB | warm | gfac | mid |
|---|---|---|---|---|---|---|---|---|---|---|
| Portra 400 | 0.28 | 1.02 | 0.18 | +0.045 | 0.000 | −0.035 | 2.0 | 0.0 | +1 |
| Gold 200 | 0.36 | 1.10 | 0.24 | +0.130 | +0.020 | −0.130 | 4.0 | 0.0 | +7 |
| Ektar 100 | 0.52 | 1.16 | 0.18 | +0.030 | 0.000 | +0.020 | 1.0 | 0.0 | 0 |
| Fuji Pro 400H | 0.24 | 0.98 | 0.20 | −0.020 | +0.020 | +0.030 | 3.0 | 0.6 | −2 |

Note: Gold 200 and Pro 400H intentionally no longer map neutral mid gray to
exactly equal RGB — that bias *is* their film character. Portra 400 and
Ektar 100 stay neutral (128 → 128, 0 → 0, 255 → 255).

The black & white CLUTs are not generated here and were left unchanged.
