#include "types.h"
/* MPEG motion compensation: gather the reference pixels a motion vector
 * points at into the predictor workspace. The reference picture is stored
 * as RAW8 macroblocks of 384 bytes (16x16 luma, then 8x8 Cb and 8x8 Cr);
 * a vector that is not macroblock-aligned needs rows from up to four
 * neighbouring macroblocks. The workspace interleaves two macroblock columns
 * per row, so each workspace row is twice as wide as a macroblock row.
 * Called once per prediction by func_00568A38 with the workspace pointer
 * held in D_00655348; the return value is not used.
 *
 * Each row is copied by a small statement macro: one for the sample copy,
 * one for the row (samples, then the row counter and both cursors). The
 * two chroma samples of a row share one transfer variable. */

typedef unsigned long Row64; /* EE ABI: unsigned long is 64 bits. */

/* Macroblocks per reference column: vertically adjacent macroblocks are
 * adjacent in memory (column-major). Provisional name/meaning. */
extern int D_00654D84;

#define REFERENCE_MB(X, Y) (reference + ((X) * D_00654D84 + (Y)) * 384)

/* Statement macros: each copies one sample (a 16-byte luma row or an
 * 8-byte chroma row) through a register. The two chroma samples of a row
 * share one transfer variable (retail reuses one register for both). */
#define COPY_QUADWORD(out, in) \
    do { *(u128 *)(out) = *(const u128 *)(in); } while (0)
#define COPY_DOUBLEWORD(out, in, transfer) \
    do { (transfer) = *(in); *(out) = (transfer); } while (0)

/* One row of the gather: copy the row's samples, then step the row counter
 * and both cursors. Cb lies 8 source words and 32 workspace words before Cr. */
#define COPY_LUMA_ROW(out, in, row) \
    do { \
        COPY_QUADWORD(out, in); \
        (row)++; (out) += 2; (in)++; \
    } while (0)
#define COPY_CHROMA_ROW(out, in, row) \
    do { \
        Row64 transfer; \
        COPY_DOUBLEWORD((out) - 32, (in) - 8, transfer); \
        COPY_DOUBLEWORD(out, in, transfer); \
        (row)++; (out) += 2; (in)++; \
    } while (0)

/* Copy the rows of one macroblock while COND holds, starting at row START,
 * into workspace column/row offset OFF. The nonempty guard precedes the
 * cursor setup. EE addresses are 32-bit; row-first integer addition is the
 * original address calculation. */
#define COPY_LUMA_ROWS(START, COND, OFF) \
    { \
        row = START; \
        if (COND) { \
            u128 *out = (u128 *)(row * 32 + (u32)workspace + (OFF) * 16); \
            const u128 *in = (const u128 *)(row * 16 + (u32)block); \
            for (; COND;) \
                COPY_LUMA_ROW(out, in, row); \
        } \
    }
#define COPY_CHROMA_ROWS(START, COND, OFF) \
    { \
        row = START; \
        if (COND) { \
            Row64 *out = (Row64 *)(row * 16 + (u32)workspace + 1280 + (OFF) * 8); \
            const Row64 *in = (const Row64 *)(row * 8 + (u32)block + 320); \
            for (; COND;) \
                COPY_CHROMA_ROW(out, in, row); \
        } \
    }

extern "C" void func_00569938(unsigned char *workspace, const unsigned char *reference,
                              int x, int y, int dx, int dy) {
    int chromaRow, mbX, mbY, lumaRow, row;
    const unsigned char *block;

    /* Full-pel position of the vector; chroma uses half the vector. */
    x += dx >> 1;
    chromaRow = (y + (dy >> 2)) & 7;
    y += dy >> 1;
    mbX = x >> 4;
    lumaRow = y & 15;
    mbY = y >> 4;

    if (dx == 0 && dy == 0) {
        block = REFERENCE_MB(mbX, mbY);
        COPY_LUMA_ROWS(0, row < 16, 0)
        COPY_CHROMA_ROWS(0, row < 8, 0)
    } else if (dx == 0) {
        /* Vertical only: lower part of this macroblock, then the top of the next. */
        block = REFERENCE_MB(mbX, mbY);
        COPY_LUMA_ROWS(lumaRow, row < 16, 0)
        COPY_CHROMA_ROWS(chromaRow, row < 8, 0)
        block = REFERENCE_MB(mbX, mbY + 1);
        COPY_LUMA_ROWS(0, row <= lumaRow, 32)
        COPY_CHROMA_ROWS(0, row <= chromaRow, 16)
    } else if (dy == 0) {
        /* Horizontal only: this macroblock and its right neighbour, side by side. */
        block = REFERENCE_MB(mbX, mbY);
        COPY_LUMA_ROWS(0, row < 16, 0)
        COPY_CHROMA_ROWS(0, row < 8, 0)
        block = REFERENCE_MB(mbX + 1, mbY);
        COPY_LUMA_ROWS(0, row < 16, 1)
        COPY_CHROMA_ROWS(0, row < 8, 1)
    } else {
        /* Both: the 2x2 neighbourhood. */
        block = REFERENCE_MB(mbX, mbY);
        COPY_LUMA_ROWS(lumaRow, row < 16, 0)
        COPY_CHROMA_ROWS(chromaRow, row < 8, 0)
        block = REFERENCE_MB(mbX, mbY + 1);
        COPY_LUMA_ROWS(0, row <= lumaRow, 32)
        COPY_CHROMA_ROWS(0, row <= chromaRow, 16)
        block = REFERENCE_MB(mbX + 1, mbY);
        COPY_LUMA_ROWS(lumaRow, row < 16, 1)
        COPY_CHROMA_ROWS(chromaRow, row < 8, 1)
        block = REFERENCE_MB(mbX + 1, mbY + 1);
        COPY_LUMA_ROWS(0, row <= lumaRow, 33)
        COPY_CHROMA_ROWS(0, row <= chromaRow, 17)
    }
}
