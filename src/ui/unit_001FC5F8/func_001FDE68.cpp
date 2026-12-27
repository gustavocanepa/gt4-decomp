/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "movie_stream.h"

/* MMI operations on whole 128-bit general registers, one instruction each. None of them touches memory, HI/LO or
 * SA. Words are numbered from the least significant one.
 *   PEXTLW  d = { b[0], a[0], b[1], a[1] }
 *   PEXTUW  d = { b[2], a[2], b[3], a[3] }
 *   PSLLW   each word of a shifted left by the constant n (0-31)
 *   PAND    128-bit a & b
 *   POR     128-bit a | b
 *
 * `volatile` protects no hardware state. The original builds the colour mask again for every quadword it writes;
 * without `volatile` the compiler builds it once. func_001C1850 and func_001C18B0 write their packed operations the
 * same way. That the original source used the qualifier is inferred, not proven. */
#define MMI_PEXTLW(d, a, b) __asm__ volatile("pextlw %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define MMI_PEXTUW(d, a, b) __asm__ volatile("pextuw %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define MMI_PSLLW(d, a, n) __asm__ volatile("psllw %0, %1, %2" : "=r"(d) : "r"(a), "i"(n))
#define MMI_PAND(d, a, b) __asm__ volatile("pand %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define MMI_POR(d, a, b) __asm__ volatile("por %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))

/* The same word in all four lanes. Only the low 32 bits of `word` are read. */
static inline u128 Splat(u32 word) {
    u128 v;
    MMI_PEXTLW(v, word, word);
    MMI_PEXTLW(v, v, v);
    return v;
}

/* Reads one quadword of `src` (four words with an alpha value in the low byte) and puts those
 * alphas into eight RGBA pixels, two quadwords, at `dst`: each value covers two pixels. The colour
 * bytes are kept. Both pointers are u128 * lvalues, 16-byte aligned, and are advanced. */
#define FILL_ALPHA(dst, src) do { \
    u128 alpha = *(src)++; \
    u128 rgb = Splat(0x00FFFFFF); \
    u128 alphaLow, pixels; \
    MMI_PSLLW(alpha, alpha, 24); \
    MMI_PEXTLW(alphaLow, alpha, alpha); \
    MMI_PAND(pixels, *(dst), rgb); \
    MMI_POR(pixels, alphaLow, pixels); \
    *(dst)++ = pixels; \
    u128 nextPixels = *(dst); \
    u128 nextRgb = Splat(0x00FFFFFF); \
    MMI_PEXTUW(alpha, alpha, alpha); \
    MMI_PAND(nextPixels, nextPixels, nextRgb); \
    MMI_POR(nextPixels, alpha, nextPixels); \
    *(dst)++ = nextPixels; \
} while (0)

extern "C" int func_004A7C60(void);

/* The colour picture, width / 2 pixels wide, is stored as strips 16 pixels (64 bytes) wide and `height` rows high.
 * The alpha picture follows it in the same layout at half the horizontal resolution, so one of its strips serves the
 * two neighbouring colour strips handled by each pass of the outer loop. Each picture holds the two fields one after
 * the other, `height` / 2 rows each. The first is used when func_004A7C60 returns 3, otherwise the second;
 * func_001FD968, which uploads the picture, tests the same value.
 *
 * `image` is a frame of the decoder's ring (libstream/frame_ring.h). The first frame is 0x80-byte aligned and the second
 * follows after the constructor's width * height * 4 bytes, so both are 16-byte aligned when that is a multiple of 16.
 * func_00562A70 writes the frame by DMA, 0x400 bytes for each 16x16 macroblock, which gives the strips. The strides here
 * hold when `height` is a multiple of 16 and `width` a multiple of 64. The two pictures take width * height * 3 bytes,
 * which fits a frame allocated for the same size.
 * Neither this function nor its caller checks that: it is what the movies have to provide. */
extern "C" void func_001FDE68(MovieStream *self, u128 *image) throw() {
    s32 field = func_004A7C60() ^ 3;
    u128 *src = (u128 *)((char *)image + self->width / 2 * self->height * 4);
    u128 *left = image;
    u128 *right = (u128 *)((char *)left + self->height * 64);
    if (field != 0) {
        src = (u128 *)((char *)src + self->height * 32);
        left = (u128 *)((char *)left + self->height * 32);
        right = (u128 *)((char *)right + self->height * 32);
    }
    for (s32 i = self->width / 64 - 1; i >= 0; i--) {
        for (s32 y = self->height / 2 - 1; y >= 0; y--) {
            for (s32 x = 1; x >= 0; x--) {
                FILL_ALPHA(left, src);
            }
            for (s32 x = 1; x >= 0; x--) {
                FILL_ALPHA(right, src);
            }
        }
        src = (u128 *)((char *)src + self->height / 2 * 64);
        left = (u128 *)((char *)left + (self->height / 2 + self->height) * 64);
        right = (u128 *)((char *)right + (self->height / 2 + self->height) * 64);
    }
}
