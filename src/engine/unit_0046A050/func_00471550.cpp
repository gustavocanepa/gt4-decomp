/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Forward DCT of one 8x8 block of a JPEG colour component (inferred). Reads block `block` of
   component `comp`'s sample plane (64 ints per block), computes C * X * C^T with the Q15 cosine
   table built by func_00470BE8 (each product scaled by the sign-split Q15 multiply fmul), scales
   each result by the component's scaled quantization factor and stores it, divided by 2^17, into
   the 64 coefficients that func_00471738 then Huffman-codes. */
#include "types.h"

struct JpegData {
    char pad0[0x24];
    s32 cosTab[8][8];      /* 0x34 from the encoder: cos((2j + 1) i pi / 16) in Q15 */
    s32 quant[3][64];
    s32 scaled[3][64];
    s32 *planes[3];
    s32 coef[64];          /* 0x740 from the encoder */
};

struct JpegEncoder {
    s32 err, detail;
    char pad8[8];
    JpegData d;
};

/* x * m with m in Q15, splitting x into its high and low 15 bits on its magnitude. */
static inline s32 fmul(s32 x, s32 m)
{
    if (x < 0) {
        x = -x;
        m = -m;
    }
    return (x >> 15) * m + (((x & 0x7FFF) * m) >> 15);
}

extern "C" void func_00471550(JpegEncoder *self, s32 comp, s32 block)
{
    JpegData *d = &self->d;
    const s32 *samples = d->planes[comp] + block * 64;
    s32 *scale = self->d.scaled[comp];
    s32 c = 0;
    s32 i, j, k;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            s32 acc = 0;
            const s32 *p = samples;
            const s32 *ci = self->d.cosTab[i];
            for (k = 0; k < 8; k++) {
                const s32 *r = self->d.cosTab[j];
                s32 sum = *p++ * *r++;
                sum += *p++ * *r++;
                sum += *p++ * *r++;
                sum += *p++ * *r++;
                sum += *p++ * *r++;
                sum += *p++ * *r++;
                sum += *p++ * *r++;
                sum += *p++ * *r++;
                acc += fmul(sum, *ci++);
            }
            acc = fmul(acc, *scale);
            scale++;
            d->coef[c++] = acc / 0x20000;
        }
    }
}
