# Color CLUT generator

`gen_clut.c` rebuilds the six color HaldCLUTs (level 16, 4096×4096) from a
single universal model. It writes a PPM to stdout; convert it to an optimized
PNG with ImageMagick:

```sh
gcc -O2 -o gen_clut gen_clut.c -lm
./gen_clut Ektar100 > ektar.ppm
magick -depth 8 ektar.ppm -define png:compression-level=9 "Kodak Ektar 100.png"
```

Stock names: `Portra160`, `Portra400`, `Portra400p1`, `Gold200`, `Ektar100`,
`Pro400H`.

## Model

For each 8-bit input RGB triple:

1. A channel-gain matrix with unit row sums (`dR`, `dG`, `dB` in the table).
   Because rows sum to 1, neutral gray is unaffected — this is where the
   Kodak/Fuji family character lives without producing a color cast.
2. A gentle S-curve on Rec.709 luminance: `t(y) = y + k·y(1−y)(2y−1)`. It is
   exactly 0 at black, 1 at white and 0.5 at mid gray, so no exposure
   correction is needed; `k` sets the contrast (0.20 … 0.52).
3. Saturation `sat` with soft chroma compression `comp`, so primaries stay
   natural instead of clipping to neon or washing out to pastel.
4. A tiny luminance-dependent tint (`warm` in 8-bit levels), zero at black,
   mid gray and white: warm highlights / cool shadows; `gfac` adds the
   green-cyan share typical of Fuji.

| Stock | k | sat | comp | dR | dG | dB | warm | gfac |
|---|---|---|---|---|---|---|---|---|
| Portra 160 | 0.20 | 0.98 | 0.16 | +0.035 | −0.005 | −0.025 | 2.0 | 0.0 |
| Portra 400 | 0.28 | 1.02 | 0.18 | +0.045 | 0.000 | −0.035 | 3.0 | 0.0 |
| Portra 400 push +1 | 0.42 | 1.08 | 0.20 | +0.045 | +0.005 | −0.030 | 2.0 | 0.0 |
| Gold 200 | 0.34 | 1.06 | 0.22 | +0.060 | +0.010 | −0.065 | 5.0 | 0.0 |
| Ektar 100 | 0.52 | 1.16 | 0.18 | +0.030 | 0.000 | +0.020 | 1.0 | 0.0 |
| Fuji Pro 400H | 0.24 | 0.98 | 0.20 | −0.020 | +0.020 | +0.030 | 2.5 | 0.5 |

The black & white CLUTs are not generated here and were left unchanged.
