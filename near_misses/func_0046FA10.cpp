/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 8 opcode rows differ after alignment (the judge's positional count is 361 of
 * 371, because the original has one extra early `addu` that shifts every later instruction).
 * Not part of the build. */
/*
 * JPEG decoder: decode the 8x8 blocks of component c for one MCU (func_00470778 decodes one
 * block, func_004719F8 runs the IDCT into dst with the given stride), save the DC predictor,
 * then either the IDCT wrote straight into the image plane (`direct`), or the block is
 * upsampled into the plane by hs = width / h: 1x (32-byte Row struct copy, unaligned
 * ldl/ldr), 2x and 4x (hand-unrolled), else a generic loop.
 *
 * What decides the shape: the column offset into the plane is two separate variables
 * (off1 for the direct path, off2 for the upsample path, both += 32 per column; the original
 * keeps them in s5/s7 with s7 = s5 copied), set after an explicit `if (col < h)` guard with a
 * do/while; `Samp *samp = self->samp` makes gcc split dc/coef addresses as (self+0xC) + ...
 * Left: the original computes &samp[c] twice (h and v addresses not CSE'd), the row-counter
 * store order, and one scheduling difference around the `hs == 2` test.
 */
struct Row { unsigned char b[32]; };
struct Samp { int h, v; };
struct Dec {
    char pad0[8];
    Samp samp[3];
    int width;
    int height;
    int direct;
    char pad2C[0x45C - 0x2C];
    int block[3][64];
    int coef[3][64];
    int dc[3];
    char padA68[0xA68 - 0xA68];
    unsigned char *image;
};
extern "C" {
int func_00470778(Dec *, int);
void func_004719F8(Dec *, int, int *, int);
}

extern "C" int func_0046FA10(Dec *self, int c)
{
    Samp *samp = self->samp;
    int v = samp[c].v;
    int h = samp[c].h;
    for (int row = 0; row < v; row++) {
        int off1, off2, col;
        col = 0;
        if (col < h) {
            off1 = (row * h) << 8;
            off2 = off1;
            do {
                    int r = func_00470778(self, c);
                    if (r != 1) return r;
                    self->dc[c] = self->coef[c][0];
                    int *buf = self->block[c];
                    int *dst = buf;
                    int stride = 8;
                    if (self->direct) {
                        stride = h * 8;
                        dst = (int *)(self->image + ((c * (self->height * self->width)) << 8) + off1);
                    }
                    func_004719F8(self, c, dst, stride);
                    if (!self->direct) {
                    int hs = self->width / h;
                    int vs = self->height / v;
                    int skip = (self->width - hs) * 8;
                    int *d = (int *)(self->image + ((c * (self->height * self->width)) << 8) + off2);
                    int *s = buf;
                    int y, j, k, n;
                    switch (hs) {
                    case 1:
                        for (y = 8; y > 0; y--) {
                            for (j = vs; j > 0; j--) {
                                *(Row *)d = *(Row *)s;
                                d += skip + 8;
                            }
                            s += 8;
                        }
                        break;
                    case 2:
                        for (y = 8; y > 0; y--) {
                            for (j = vs; j > 0; j--) {
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s++;
                                s -= 8;
                                d += skip;
                            }
                            s += 8;
                        }
                        break;
                    case 4:
                        for (y = 8; y > 0; y--) {
                            for (j = vs; j > 0; j--) {
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                *d++ = *s; *d++ = *s; *d++ = *s; *d++ = *s++;
                                s -= 8;
                                d += skip;
                            }
                            s += 8;
                        }
                        break;
                    default:
                        for (y = 8; y > 0; y--) {
                            for (j = vs; j > 0; j--) {
                                for (k = 8; k > 0; k--) {
                                    for (n = hs; n > 0; n--) *d++ = *s;
                                    s++;
                                }
                                s -= 8;
                                d += skip;
                            }
                            s += 8;
                        }
                        break;
                    }
                }
                    off1 += 32;
                    off2 += 32;
            } while (++col < h);
        }
    }
    return 1;
}
