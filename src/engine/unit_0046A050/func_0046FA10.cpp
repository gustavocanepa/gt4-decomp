/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Decodes the 8x8 blocks of one colour component for one JPEG MCU (inferred; the owning decoder is not
 * identified). The component covers h x v blocks (its sampling factors). For each block, func_00470778
 * decodes the Huffman-coded coefficients, the DC value is kept as the component's predictor, and
 * func_004719F8 runs the inverse DCT. When the decoder writes straight into the image planes
 * (`direct`), the IDCT output goes to the block's place in the component's plane. Otherwise the
 * IDCT writes into the component's block buffer, which is then upsampled into the plane by
 * maxH / h horizontally (1x as a 32-byte row copy, 2x and 4x unrolled, any other factor with a
 * generic loop) and maxV / v vertically. Each plane holds maxH * maxV blocks of 64 ints. Returns 1,
 * or the decoder's error code. */
typedef int s32;

struct Row32 { unsigned char b[32]; };
struct Sampling { s32 factor[3][2]; };  /* per component: horizontal, vertical */
struct JpegDecoder {
    char pad0[8];
    Sampling sampling;      /* 0x08 */
    s32 maxH;               /* 0x20 */
    s32 maxV;               /* 0x24 */
    s32 direct;             /* 0x28 */
    char pad2C[0x45C - 0x2C];
    s32 block[3][64];       /* 0x45C: IDCT output */
    s32 coef[3][64];        /* 0x75C: decoded coefficients */
    s32 lastDc[3];          /* 0xA5C */
    unsigned char *image;   /* 0xA68 */
};

extern "C" {
s32 func_00470778(JpegDecoder *decoder, s32 component);
void func_004719F8(JpegDecoder *decoder, s32 component, s32 *out, s32 stride);
}

extern "C" s32 func_0046FA10(JpegDecoder *self, s32 c)
{
    Sampling *sampling = &self->sampling;
    s32 v = sampling->factor[c][1];
    s32 h = sampling->factor[c][0];
    for (s32 row = 0; row < v; row++) {
        for (s32 col = 0; col < h; col++) {
            s32 result = func_00470778(self, c);
            if (result != 1) return result;
            self->lastDc[c] = self->coef[c][0];
            s32 *buf = self->block[c];
            s32 *out = buf;
            s32 stride = 8;
            if (self->direct) {
                stride = h * 8;
                out = (s32 *)(self->image + ((c * (self->maxV * self->maxH)) << 8)) + row * h * 64 + col * 8;
            }
            func_004719F8(self, c, out, stride);
            if (!self->direct) {
                s32 *dst = (s32 *)(self->image + ((c * (self->maxV * self->maxH)) << 8)) + row * h * 64 + col * 8;
                s32 *src = buf;
                s32 scaleX = self->maxH / h;
                s32 scaleY = self->maxV / v;
                s32 skip = (self->maxH - scaleX) * 8;
                s32 y, rep, x, n;
                switch (scaleX) {
                case 1:
                    for (y = 8; y > 0; y--) {
                        for (rep = scaleY; rep > 0; rep--) {
                            *(Row32 *)dst = *(Row32 *)src;
                            dst += skip + 8;
                        }
                        src += 8;
                    }
                    break;
                case 2:
                    for (y = 8; y > 0; y--) {
                        for (rep = scaleY; rep > 0; rep--) {
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src++;
                            src -= 8;
                            dst += skip;
                        }
                        src += 8;
                    }
                    break;
                case 4:
                    for (y = 8; y > 0; y--) {
                        for (rep = scaleY; rep > 0; rep--) {
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            *dst++ = *src; *dst++ = *src; *dst++ = *src; *dst++ = *src++;
                            src -= 8;
                            dst += skip;
                        }
                        src += 8;
                    }
                    break;
                default:
                    for (y = 8; y > 0; y--) {
                        for (rep = scaleY; rep > 0; rep--) {
                            for (x = 8; x > 0; x--) {
                                for (n = scaleX; n > 0; n--) *dst++ = *src;
                                src++;
                            }
                            src -= 8;
                            dst += skip;
                        }
                        src += 8;
                    }
                    break;
                }
            }
        }
    }
    return 1;
}
