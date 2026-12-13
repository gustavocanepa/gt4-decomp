/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * JPEG decoder: decode the 8x8 blocks of component c for one MCU (func_00470778 decodes one
 * block, func_004719F8 runs the IDCT into dst with the given stride), save the DC predictor,
 * then either the IDCT wrote straight into the image plane (`direct`), or the block is
 * upsampled into the plane by hs = width / h: 1x (32-byte Row struct copy, unaligned
 * ldl/ldr), 2x and 4x (hand-unrolled), else a generic loop.
 *
 * What decides the shape: the plane offset (row * h * 8 + col) * 32 is written inline in both
 * paths, so loop.c strength-reduces it into two givs (s5, s7 = s5, both += 32); it is added
 * as int in front of the plane base (`off + ((int)image + plane)`) for the addu operand order.
 * h is read through a pointer that is then repointed at samp before v is read, so cse does not
 * share &samp[c] (the original computes that address twice).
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
    unsigned char *image;
};
extern "C" {
int func_00470778(Dec *, int);
void func_004719F8(Dec *, int, int *, int);
}

extern "C" int func_0046FA10(Dec *self, int c)
{
    Samp *samp = self->samp;
    Samp *p = &samp[c];
    int h = p->h;
    p = samp;
    int v = p[c].v;
    for (int row = 0; row < v; row++) {
        for (int col = 0; col < h; col++) {
            int r = func_00470778(self, c);
            if (r != 1) return r;
            self->dc[c] = self->coef[c][0];
            int *buf = self->block[c];
            int *dst = buf;
            int stride = 8;
            if (self->direct) {
                stride = h * 8;
                dst = (int *)(((row * h * 8 + col) * 32) + ((int)self->image + ((c * (self->height * self->width)) << 8)));
            }
            func_004719F8(self, c, dst, stride);
            if (!self->direct) {
                int hs = self->width / h;
                int skip = (self->width - hs) * 8;
                int *s = buf;
                int *d = (int *)(((row * h * 8 + col) * 32) + ((int)self->image + ((c * (self->height * self->width)) << 8)));
                int vs = self->height / v;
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
        }
    }
    return 1;
}
