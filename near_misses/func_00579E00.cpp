/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 15 of 77 instructions differ, register choices around the prologue and loop guard.
 * Not part of the build. The original keeps the start in s1 and len in s0 and runs the loop on a
 * copy of the cursor; here the saved start lands in s0 and len in s1. */
/* Inverse of func_00579F38: descrambles len bytes from src into dst (dst may equal src) and checks
 * them against check. The key is a float in [0.5, 2) built from the low 24 bits of check. Each
 * input byte is XORed with bytes 0-2 of the key's bit pattern; the key is then multiplied by
 * D_00655888[input byte] and divided by a float whose mantissa is the key's three low bytes passed
 * through the S-box D_00655C90. Returns whether the CRC-32 of the output (func_00572C90), with its
 * top byte replaced by the first output byte, equals check. */
#include "types.h"

static inline u32 toBits(float f) { u32 i; __asm__("mfc1 %0,%1" : "=r"(i) : "f"(f)); return i; }
static inline float toFloat(u32 i) { float f; __asm__("mtc1 %1,%0" : "=f"(f) : "r"(i)); return f; }

extern "C" s32 func_00572C90(const void *data, s32 len);
extern u8 D_00655C90[];
extern float D_00655888[];

extern "C" s32 func_00579E00(u8 *dst, const u8 *src, s32 len, u32 check)
{
    u8 *start = dst;
    float key = toFloat((check & 0xFFFFFF) | 0x3F000000);
    u8 *end = dst + len;
    while (dst != end) {
        u32 k = toBits(key);
        u8 c = *src;
        *dst++ = c ^ (k >> 8) ^ (k ^ (k >> 16));
        u32 b0 = D_00655C90[k & 0xFF], b1 = D_00655C90[(k >> 8) & 0xFF], b2 = D_00655C90[(k >> 16) & 0xFF];
        u32 next = (b0 << 16) | (b1 << 8) | b2;
        src++;
        key = D_00655888[c] * key / toFloat(next | 0x3F000000);
    }
    u32 sum = func_00572C90(start, len);
    if (len != 0)
        sum = (sum & 0xFFFFFF) | (start[0] << 24);
    return sum == check;
}
