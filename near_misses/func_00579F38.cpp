/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 47 of 72 instructions differ (the draft is 71 long, one short; 38 once aligned).
 * Not part of the build. (match.py check prints 46 of 71: it cuts the original to the length of a
 * draft that ends in jr $ra.)
 * D75: early return for n == 0 instead of wrapping the body in if (n) (47 -> 46 row by row).
 * D63: m = D_00655888[c] * state computed before the store, then src++, then the substituted
 * divisor (55 with the store first). Left: retail allocates dst/src/n to s0/s1/s2, ours n to s0
 * (global-alloc priority: n has 4 refs over a short life, more than dst's), so every register
 * in the loop and the prologue differs; retail also builds the divisor as ((a | b) | e) | K with
 * the s16 lookup last and keeps the bne delay slot empty (src++ mid-body). Countdown, indexed and
 * src-based loop forms: 47-54. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

static inline u32 bits(f32 f) { union { f32 f; u32 u; } b; b.f = f; return b.u; }
static inline f32 real(u32 u) { union { u32 u; f32 f; } b; b.u = u; return b.f; }

extern "C" s32 func_00572C90(u8 *data, s32 len);
extern f32 D_00655888[256];
extern u8 D_00655C90[256];

/* Stream cipher over a float-valued state: each output byte mixes the input with the state's
   low bytes; the state is then multiplied by a per-byte factor and divided by a value built
   from three substituted state bytes. Returns the input checksum with the first byte on top. */
extern "C" s32 func_00579F38(u8 *dst, u8 *src, s32 n) {
    u32 sum = func_00572C90(src, n);
    if (n == 0)
        return sum;
    u32 low = sum & 0xFFFFFF;
    sum = low | (src[0] << 24);
    f32 state = real(low | 0x3F000000);
    u8 *end = dst + n;
    while (dst != end) {
        u32 s = bits(state);
        u32 s8 = s >> 8;
        u32 s16 = s >> 16;
        u8 c = src[0] ^ s8 ^ (s ^ s16);
        f32 m = D_00655888[c] * state;
        *dst++ = c;
        src++;
        u32 d = (D_00655C90[s & 0xFF] << 16) | (D_00655C90[s8 & 0xFF] << 8) | D_00655C90[s16 & 0xFF] | 0x3F000000;
        state = m / real(d);
    }
    return sum;
}
