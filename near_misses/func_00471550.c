/* compiler: ee-gcc2.96-nsa-nogcse */
/* NOT MATCHING: 3 of 122 instructions differ. Not part of the build. */
/*
 * 8x8 fixed-point matrix pass: for each output (i, j), dot each 8-entry row of the selected
 * table (tables[n] + m * 256 bytes, walked with a post-incremented pointer) with row j of the
 * 8x8 matrix at +0x34, scale the sum by a[i][k] with a sign-split 15-bit multiply, accumulate,
 * scale by scale[n][i*8+j] and store acc / 0x20000 into the 8x8 output at +0x740.
 *
 * What decides the shape: the innermost loop is a goto loop (k counts 7..0), so loop.c does not
 * hoist the eight row loads out of it; the middle loop is a real for (j) that loop.c reverses
 * (s3 counts down) and strength-reduces; the row is read through a char pointer stepped by 0x20
 * with the 0x34.. offsets written out (indexing self->a[j][q] bases the giv at +0x50 instead);
 * scale is incremented after the store; the output pointer q = o + 0x730 is set at the top of
 * each i, with r set before q; nsa-nogcse.
 *
 * Left (3 rows): o = self + 0x10 is issued before the lw of tables[n]; retail sets it after the
 * 0x1FFFF constant and the a[i] row pointer that loop.c hoists into the outer preheader, as if
 * it were loop-made too.
 */
typedef int s32;
typedef struct Obj { char pad0[0x34]; s32 a[8][8]; char pad134[0x740 - 0x134]; s32 out[8][8]; } Obj;
static inline s32 fmul(s32 x, s32 m)
{
    if (x < 0) {
        x = -x;
        m = -m;
    }
    return (x >> 15) * m + (((x & 0x7FFF) * m) >> 15);
}
void func_00471550(Obj *self, s32 n, s32 m)
{
    s32 *tbl;
    s32 *scale;
    char *o;
    s32 i, j, k;
    tbl = (s32 *)(((char **)((char *)self + 0x734))[n] + (m << 8));
    scale = (s32 *)((char *)self + 0x434 + (n << 8));
    o = (char *)self + 0x10;
    for (i = 0; i < 8; i++) {
        char *r;
        s32 *q;
        r = (char *)self;
        q = (s32 *)(o + 0x730);
        for (j = 0; j < 8; j++) {
            s32 acc = 0;
            s32 *p = tbl;
            s32 *b = self->a[i];
            k = 7;
        kl:
            {
                s32 sum;
                sum = *p++ * *(s32 *)(r + 0x34);
                sum += *p++ * *(s32 *)(r + 0x38);
                sum += *p++ * *(s32 *)(r + 0x3C);
                sum += *p++ * *(s32 *)(r + 0x40);
                sum += *p++ * *(s32 *)(r + 0x44);
                sum += *p++ * *(s32 *)(r + 0x48);
                sum += *p++ * *(s32 *)(r + 0x4C);
                sum += *p++ * *(s32 *)(r + 0x50);
                acc += fmul(sum, *b++);
            }
            if (--k >= 0) goto kl;
            acc = fmul(acc, *scale);
            *q++ = acc / 0x20000;
            scale++;
            o += 4;
            r += 0x20;
        }
    }
}
