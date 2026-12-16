/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inferred: sets up the JPEG decoder for an image. Frees the previous planes (func_00470D60) and
   clears the per-component block counters, checks the sampling factors (func_00471F90; each must be
   1, 2 or 4), copies them and records their maxima and minima, and allocates one h*v*256-byte plane
   per component. Builds the three quantization tables from the luminance and chrominance base tables
   scaled by quality (100 - quality over 50 from 50 up, 50 over quality below; clamped to 1..255) and
   the AAN-scaled tables (base factor 0x5A82, sqrt(1/2) in Q15, on the first row and column) used
   by the IDCT. Returns 1, or 0 with the error state set. */
#include "types.h"

struct Sampling { s32 h, v; };

struct JpegSetup {
    s32 state;
    s32 error;
    s32 ready;
    Sampling sampling[3];
    s32 maxH, maxV, minH, minV;
    char pad34[0x134 - 0x34];
    s32 quant[3][64];
    s32 scaled[3][64];
    void *planes[3];
    char pad740[0x840 - 0x740];
    s32 blockCounts[3];
};

extern "C" {
extern const s32 D_006ABAB8[64]; /* luminance base table */
extern const s32 D_006ABBB8[64]; /* chrominance base table */
void func_00470D60(JpegSetup *self);
s32 func_00471F90(const void *sampling);
s32 func_00471F10(const void *sampling);
s32 func_00471F30(const void *sampling);
s32 func_00471F50(const void *sampling);
s32 func_00471F70(const void *sampling);
void *func_00575DC8(u32 size);
}

extern "C" s32 func_00470DF0(JpegSetup *self, const void *sampling, s32 quality) {
    func_00470D60(self);
    s32 i;
    for (i = 2; i >= 0; i--)
        self->blockCounts[i] = 0;

    if (func_00471F90(sampling) == 0) {
        self->state = 1;
        self->error = 1;
        return 0;
    }

    __builtin_memcpy(self->sampling, sampling, sizeof(self->sampling));
    Sampling *comp = self->sampling;
    self->maxH = func_00471F10(sampling);
    self->maxV = func_00471F30(sampling);
    self->minH = func_00471F50(sampling);
    self->minV = func_00471F70(sampling);

    for (i = 0; i < 3; i++, comp++) {
        void *plane = func_00575DC8(comp->h * comp->v << 8);
        self->planes[i] = plane;
        if (plane == 0) {
            self->state = 2;
            self->error = 1;
            return 0;
        }
    }

    s32 scale;
    if (quality >= 50) {
        scale = 100 - quality;
        if (scale < 0)
            scale = 0;
        for (i = 0; i < 64; i++) {
            s32 value = D_006ABAB8[i] * scale / 50;
            self->quant[0][i] = value;
            value = D_006ABBB8[i] * scale / 50;
            self->quant[1][i] = value;
            value = D_006ABBB8[i] * scale / 50;
            self->quant[2][i] = value;
        }
    } else {
        scale = quality;
        if (scale <= 0)
            scale = 1;
        for (i = 0; i < 64; i++) {
            s32 value = D_006ABAB8[i] * 50 / scale;
            self->quant[0][i] = value;
            value = D_006ABBB8[i] * 50 / scale;
            self->quant[1][i] = value;
            value = D_006ABBB8[i] * 50 / scale;
            self->quant[2][i] = value;
        }
    }

    s32 t;
    for (t = 0; t < 3; t++) {
        for (i = 0; i < 64; i++) {
            scale = self->quant[t][i];
            if (scale <= 0)
                scale = 1;
            if (scale > 255)
                scale = 255;
            self->quant[t][i] = scale;
        }
        s32 k = 0;
        s32 rowFactor = 0x5A82;
        s32 row;
        for (row = 0; row < 8; row++) {
            /* rowFactor * 0x5A82 in Q15, the low and high halves multiplied separately */
            s32 magnitude = rowFactor;
            s32 factor = 0x5A82;
            if (rowFactor < 0) {
                magnitude = -rowFactor;
                factor = -0x5A82;
            }
            s32 product = (magnitude >> 15) * factor + ((magnitude & 0x7FFF) * factor >> 15);
            s32 col;
            for (col = 0; col < 8; col++, k++) {
                self->scaled[t][k] = product / self->quant[t][k];
                product = rowFactor;
            }
            rowFactor = 0x8000;
        }
    }
    self->error = 0;
    self->ready = 1;
    return 1;
}
