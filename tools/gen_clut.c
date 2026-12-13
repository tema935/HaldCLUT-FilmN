/*
 * Generate a level-16 HaldCLUT with a gentle, universal film curve.
 *
 * Model (all in 0..1 gamma-encoded RGB):
 *   1. channel-gain matrix with unit row sums -> neutral greys are untouched
 *   2. gentle S-curve on luminance (identity at 0, 0.5 and 1)
 *   3. saturation with soft chroma compression (keeps primaries natural)
 *   4. clamp to [0,1]
 *
 * Usage: gen_clut STOCK > out.ppm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    const char *name;
    double k;      /* S-curve contrast strength                     */
    double sat;    /* saturation multiplier                         */
    double comp;   /* chroma compression (higher = flatter extremes)*/
    double d[3];   /* per-channel gain (row-sum-preserving matrix)   */
    double warm;   /* 8-bit warm-highlight / cool-shadow tint       */
    double gfac;   /* green share of the tint (Fuji = green-cyan)    */
    double mid;    /* 8-bit warm bias in midtones (plateau, 0 at extremes) */
} Stock;

static const Stock stocks[] = {
    /* name              k     sat   comp    dR      dG      dB      warm gfac  mid */
    { "Portra400",      0.28, 1.02, 0.18, { 0.045,  0.000, -0.035 }, 2.0, 0.0,  1.0 },
    { "Gold200",        0.36, 1.10, 0.24, { 0.130,  0.020, -0.130 }, 4.0, 0.0,  7.0 },
    { "Ektar100",       0.52, 1.16, 0.18, { 0.030,  0.000,  0.020 }, 1.0, 0.0,  0.0 },
    { "Pro400H",        0.24, 0.98, 0.20, { -0.020, 0.020,  0.030 }, 3.0, 0.6, -2.0 },
};

#define N 16
#define M (N*N)      /* 256 levels per channel */
#define K (N*N*N)    /* 4096 image side      */

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s STOCK\n", argv[1]);
        return 2;
    }
    const Stock *s = NULL;
    for (size_t i = 0; i < sizeof(stocks)/sizeof(stocks[0]); i++)
        if (!strcmp(argv[1], stocks[i].name)) { s = &stocks[i]; break; }
    if (!s) { fprintf(stderr, "unknown stock: %s\n", argv[1]); return 2; }

    /* Precompute tone curve at fine resolution. */
   #define TN 4096
    static double tone[TN+1];
    for (int i = 0; i <= TN; i++) {
        double y = (double)i / TN;
        double bump = y * (1.0 - y) * (2.0*y - 1.0);
        double t = y + s->k * bump;
        tone[i] = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
    }

    static unsigned char *buf;
    buf = malloc((size_t)K * K * 3);
    if (!buf) { fprintf(stderr, "out of memory\n"); return 1; }

    for (int r = 0; r < M; r++) {
      for (int g = 0; g < M; g++) {
        for (int b = 0; b < M; b++) {
            double in[3] = { r/255.0, g/255.0, b/255.0 };
            double c[3];
            /* row-sum-preserving channel gain */
            for (int ch = 0; ch < 3; ch++) {
                double other = 0.0;
                for (int j = 0; j < 3; j++) if (j != ch) other += in[j];
                c[ch] = (1.0 + s->d[ch]) * in[ch] - 0.5 * s->d[ch] * other;
            }
            double y = 0.2126*c[0] + 0.7152*c[1] + 0.0722*c[2];
            if (y < 0.0) y = 0.0; else if (y > 1.0) y = 1.0;

            double fi = y * TN;
            int ti = (int)fi;
            if (ti >= TN) ti = TN-1;
            double yt = tone[ti] + (tone[ti+1] - tone[ti]) * (fi - ti);

            double cr = c[0]-y, cg = c[1]-y, cb = c[2]-y;
            double cnorm = sqrt(cr*cr + cg*cg + cb*cb);
            double seff = s->sat / (1.0 + s->comp * cnorm);

            /* Two tints, both vanishing at true black and white:
               - "warm": warm highlights / cool shadows, zero at mid grey
               - "mid" : warm (or cool) bias across the midtones plateau   */
            double w = 6.0 * yt * (1.0 - yt) * (2.0*yt - 1.0);
            double wm_a = (yt - 0.05) / 0.2;
            double wm_b = (0.95 - yt) / 0.2;
            if (wm_a < 0.0) wm_a = 0.0; else if (wm_a > 1.0) wm_a = 1.0;
            if (wm_b < 0.0) wm_b = 0.0; else if (wm_b > 1.0) wm_b = 1.0;
            double wm = wm_a * wm_b;
            double tint[3] = { s->warm*w + s->mid*wm,
                              (s->warm*w + s->mid*wm) * s->gfac,
                             -(s->warm*w + s->mid*wm) };

            double out[3];
            for (int ch = 0; ch < 3; ch++) {
                double v = yt + seff * (ch==0?cr:(ch==1?cg:cb)) + tint[ch]/255.0;
                if (v < 0.0) v = 0.0; else if (v > 1.0) v = 1.0;
                out[ch] = v;
            }

            /* HaldCLUT placement: x = r + (g%N)*M, y = b*N + g/N */
            int x = r + (g % N) * M;
            int yy = b * N + (g / N);
            size_t idx = ((size_t)yy * K + x) * 3;
            buf[idx  ] = (unsigned char)(out[0]*255.0 + 0.5);
            buf[idx+1] = (unsigned char)(out[1]*255.0 + 0.5);
            buf[idx+2] = (unsigned char)(out[2]*255.0 + 0.5);
        }
      }
    }

    printf("P6\n%d %d\n255\n", K, K);
    fwrite(buf, 1, (size_t)K*K*3, stdout);
    free(buf);
    return 0;
}
