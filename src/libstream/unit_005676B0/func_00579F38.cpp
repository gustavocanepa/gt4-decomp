/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Checksums and scrambles a buffer: returns the CRC-32 of src (func_00572C90) with its top byte
 * replaced by src[0], and writes len scrambled bytes to dst (dst may equal src). The key is a
 * float in [0.5, 2) built from the low 24 bits of the CRC; bits holds its raw bit pattern. Each
 * byte is XORed with bytes 0-2 of the pattern; the key is then multiplied by D_00655888[out byte]
 * and divided by a float whose mantissa is the three bytes passed through the S-box D_00655C90.
 * func_00579E00 reverses it. */
#include "types.h"

static inline u32 toBits(float f) { u32 i; __asm__("mfc1 %0,%1" : "=r"(i) : "f"(f)); return i; }
static inline float toFloat(u32 i) { float f; __asm__("mtc1 %1,%0" : "=f"(f) : "r"(i)); return f; }

extern "C" s32 func_00572C90(const void *data, s32 len);
extern u8 D_00655C90[];
extern float D_00655888[];

extern "C" u32 func_00579F38(void *out, const void *in, s32 len)
{
    u8 *dst = (u8 *)out;
    const u8 *src = (const u8 *)in;
    u32 sum = func_00572C90(src, len);
    if (len != 0) {
        u32 bits = sum & 0xFFFFFF;
        sum = bits | (src[0] << 24);
        bits |= 0x3F000000;
        float key = toFloat(bits);
        u8 *end = dst + len;
        while (dst != end) {
            bits = toBits(key);
            u32 b1 = bits >> 8;
            u32 b2 = bits >> 16;
            u32 c = *src++;
            c = (c ^ bits ^ (b1 ^ b2)) & 0xFF;
            *dst++ = c;
            u32 mantissa = (D_00655C90[bits & 0xFF] << 16) | (D_00655C90[b1 & 0xFF] << 8) | D_00655C90[b2 & 0xFF];
            bits = mantissa | 0x3F000000;
            key = D_00655888[c] * key / toFloat(bits);
        }
    }
    return sum;
}
