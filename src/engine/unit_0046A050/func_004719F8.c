/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inverse DCT of one 8x8 block of a JPEG colour component (inferred): the AAN fast integer IDCT
 * in the form of the IJG's jidctfst.c (libjpeg 6, 8-bit constants, the shift macros of a
 * RIGHT_SHIFT_IS_UNSIGNED build), adapted to 32-bit coefficients. Pass 1 dequantizes the
 * component's coefficients column by column into a workspace, pass 2 transforms the rows,
 * rounds and clamps through the sample range-limit table and writes one int per sample, `stride`
 * ints apart from row to row. A column or row whose AC terms are all zero takes the DC-only
 * shortcut. Called by func_0046FA10 for each decoded block. */
typedef int s32;

struct JpegDecoder {
    char pad0[0x130];
    s32 quant[3][66];           /* 0x130: dequantization table of each component */
    char pad448[0x75C - 0x448];
    s32 coef[3][64];            /* 0x75C: decoded coefficients of each component */
};

extern unsigned char D_006ACA50[];  /* sample range-limit table (clamps to 0..255) */

#define DCTSIZE 8
#define CONST_BITS 8
#define PASS1_BITS 2

#define FIX_1_082392200 277
#define FIX_1_414213562 362
#define FIX_1_847759065 473
#define FIX_2_613125930 669

/* Arithmetic right shift built from a logical one. */
#define RIGHT_SHIFT(x, shft) \
    ((shift_temp = (x)) < 0 ? \
     (shift_temp >> (shft)) | ((~((s32)0)) << (32 - (shft))) : \
     (shift_temp >> (shft)))
#define MULTIPLY(var, c) RIGHT_SHIFT((var) * (c), CONST_BITS)
#define DEQUANTIZE(coef, q) ((coef) * (q))
#define IDESCALE(x, n) ((int)RIGHT_SHIFT((x) + (1 << ((n) - 1)), n))
#define RANGE_MASK 0x3FF

void func_004719F8(struct JpegDecoder *decoder, s32 component, s32 *output, s32 stride)
{
    s32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    s32 tmp10, tmp11, tmp12, tmp13;
    s32 z5, z10, z11, z12, z13;
    s32 *inptr;
    s32 *quantptr;
    s32 *wsptr;
    unsigned char *range_limit = D_006ACA50;
    s32 ctr;
    s32 workspace[DCTSIZE * DCTSIZE];
    s32 shift_temp;

    /* Pass 1: columns from the coefficients into the workspace. */
    inptr = decoder->coef[component];
    quantptr = decoder->quant[component];
    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; ctr--) {
        /* Columns with no AC terms (common) take the DC-only shortcut. */
        tmp0 = inptr[DCTSIZE * 1] | inptr[DCTSIZE * 2] | inptr[DCTSIZE * 3] | inptr[DCTSIZE * 4] |
               inptr[DCTSIZE * 5] | inptr[DCTSIZE * 6] | inptr[DCTSIZE * 7];
        if (tmp0 == 0) {
            s32 dcval = DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]);
            wsptr[DCTSIZE * 0] = dcval;
            wsptr[DCTSIZE * 1] = dcval;
            wsptr[DCTSIZE * 2] = dcval;
            wsptr[DCTSIZE * 3] = dcval;
            wsptr[DCTSIZE * 4] = dcval;
            wsptr[DCTSIZE * 5] = dcval;
            wsptr[DCTSIZE * 6] = dcval;
            wsptr[DCTSIZE * 7] = dcval;
            inptr++;
            quantptr++;
            wsptr++;
            continue;
        }

        tmp0 = DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]);
        tmp1 = DEQUANTIZE(inptr[DCTSIZE * 2], quantptr[DCTSIZE * 2]);
        tmp2 = DEQUANTIZE(inptr[DCTSIZE * 4], quantptr[DCTSIZE * 4]);
        tmp3 = DEQUANTIZE(inptr[DCTSIZE * 6], quantptr[DCTSIZE * 6]);

        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;

        tmp13 = tmp1 + tmp3;
        tmp12 = MULTIPLY(tmp1 - tmp3, FIX_1_414213562) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        tmp4 = DEQUANTIZE(inptr[DCTSIZE * 1], quantptr[DCTSIZE * 1]);
        tmp5 = DEQUANTIZE(inptr[DCTSIZE * 3], quantptr[DCTSIZE * 3]);
        tmp6 = DEQUANTIZE(inptr[DCTSIZE * 5], quantptr[DCTSIZE * 5]);
        tmp7 = DEQUANTIZE(inptr[DCTSIZE * 7], quantptr[DCTSIZE * 7]);

        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;

        tmp7 = z11 + z13;
        tmp11 = MULTIPLY(z11 - z13, FIX_1_414213562);

        z5 = MULTIPLY(z10 + z12, FIX_1_847759065);
        tmp10 = MULTIPLY(z12, FIX_1_082392200) - z5;
        tmp12 = MULTIPLY(z10, -FIX_2_613125930) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        wsptr[DCTSIZE * 0] = tmp0 + tmp7;
        wsptr[DCTSIZE * 7] = tmp0 - tmp7;
        wsptr[DCTSIZE * 1] = tmp1 + tmp6;
        wsptr[DCTSIZE * 6] = tmp1 - tmp6;
        wsptr[DCTSIZE * 2] = tmp2 + tmp5;
        wsptr[DCTSIZE * 5] = tmp2 - tmp5;
        wsptr[DCTSIZE * 4] = tmp3 + tmp4;
        wsptr[DCTSIZE * 3] = tmp3 - tmp4;

        inptr++;
        quantptr++;
        wsptr++;
    }

    /* Pass 2: rows from the workspace into the output samples. */
    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; ctr--) {
        /* Rows with no AC terms take the DC-only shortcut. */
        tmp0 = wsptr[1] | wsptr[2] | wsptr[3] | wsptr[4] | wsptr[5] | wsptr[6] | wsptr[7];
        if (tmp0 == 0) {
            s32 dcval = range_limit[IDESCALE(wsptr[0], PASS1_BITS + 3) & RANGE_MASK];
            output[0] = dcval;
            output[1] = dcval;
            output[2] = dcval;
            output[3] = dcval;
            output[4] = dcval;
            output[5] = dcval;
            output[6] = dcval;
            output[7] = dcval;
            wsptr += DCTSIZE;
            output += stride;
            continue;
        }

        tmp10 = wsptr[0] + wsptr[4];
        tmp11 = wsptr[0] - wsptr[4];

        tmp13 = wsptr[2] + wsptr[6];
        tmp12 = MULTIPLY(wsptr[2] - wsptr[6], FIX_1_414213562) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        z13 = wsptr[5] + wsptr[3];
        z10 = wsptr[5] - wsptr[3];
        z11 = wsptr[1] + wsptr[7];
        z12 = wsptr[1] - wsptr[7];

        tmp7 = z11 + z13;
        tmp11 = MULTIPLY(z11 - z13, FIX_1_414213562);

        z5 = MULTIPLY(z10 + z12, FIX_1_847759065);
        tmp10 = MULTIPLY(z12, FIX_1_082392200) - z5;
        tmp12 = MULTIPLY(z10, -FIX_2_613125930) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        output[0] = range_limit[IDESCALE(tmp0 + tmp7, PASS1_BITS + 3) & RANGE_MASK];
        output[7] = range_limit[IDESCALE(tmp0 - tmp7, PASS1_BITS + 3) & RANGE_MASK];
        output[1] = range_limit[IDESCALE(tmp1 + tmp6, PASS1_BITS + 3) & RANGE_MASK];
        output[6] = range_limit[IDESCALE(tmp1 - tmp6, PASS1_BITS + 3) & RANGE_MASK];
        output[2] = range_limit[IDESCALE(tmp2 + tmp5, PASS1_BITS + 3) & RANGE_MASK];
        output[5] = range_limit[IDESCALE(tmp2 - tmp5, PASS1_BITS + 3) & RANGE_MASK];
        output[4] = range_limit[IDESCALE(tmp3 + tmp4, PASS1_BITS + 3) & RANGE_MASK];
        output[3] = range_limit[IDESCALE(tmp3 - tmp4, PASS1_BITS + 3) & RANGE_MASK];

        wsptr += DCTSIZE;
        output += stride;
    }
}
