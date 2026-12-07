/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Driver tone mix (inferred): weighted average over table[first..last) of three u16 channels
 * (clamped 0x400/0x400/0x100) by D_00623E40[i], scaled *700/denom and clamped; left/right bytes
 * *300/255 from table[half+0x18/0x1C] picked by func_00468A40's sign; three func_00468BC8 calls
 * into obj+0x14 -> +0xB8.. .
 * Contrived: the left/right levels are read through byte-offset locals (half * 2 + 0x30 / 0x38)
 * instead of table[half + 0x18] / table[half + 0x1C]. Written as array indexes, cse shares the
 * whole address (table + half*2) between the two blocks; retail shares only half*2 (it stays
 * live in $a0, pushing func_00468A40's result to $a1) and recomputes the sum, which the
 * post-reload CSE then drops. The offset locals keep the two sums separate until combine. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Tone { u8 base; s8 range; };
struct Mix { u8 enable; u8 pad; Tone tone[3]; };
extern "C" u8 D_00623E40[];
extern "C" Mix D_00623E48;

struct Sub { char pad0[0xB8]; f32 out[3]; };
struct Obj {
    char pad0[0x14];
    Sub sub;
};

extern "C" s32 func_00468458(Obj *obj);
extern "C" void func_00467BE8(s32 n, s32 *first, s32 *last);
extern "C" s32 func_00468A40(Obj *obj);
extern "C" f32 func_00468BC8(s32 base, s32 range, u32 level);

extern "C" void func_00468C50(Obj *obj)
{
    if (!D_00623E48.enable) return;
    u16 *table = (u16 *)((char *)obj + 0x8C);
    u32 sumA = 0;
    s32 n = func_00468458(obj);
    s32 first, last;
    u32 denomA = 0;
    func_00467BE8(n, &first, &last);
    u32 sumB = 0, denomB = 0, sumC = 0, denomC = 0;
    for (s32 i = first; i < last; i++) {
        u16 a = table[i];
        u8 w = D_00623E40[i];
        u16 b = table[i + 8];
        u16 c = table[i + 16];
        u32 clipped;
        clipped = a < 0x401U ? a : 0x400U;
        sumA = clipped * w + sumA;
        clipped = b < 0x401U ? b : 0x400U;
        sumB = clipped * w + sumB;
        clipped = c < 0x101U ? c : 0x100U;
        sumC = clipped * w + sumC;
        denomA += w << 10;
        denomB += w << 10;
        denomC += w << 8;
    }
    s32 half = n / 2;
    u32 left = 0xFF;
    u32 right = 0xFF;
    s32 side = func_00468A40(obj);
    if (side >= 0) {
        s32 leftOffset = half * 2 + 0x30;
        left = *(u16 *)((char *)table + leftOffset) >> 8;
    }
    if (side > 0) {
        s32 rightOffset = half * 2 + 0x38;
        right = *(u16 *)((char *)table + rightOffset) >> 8;
    }
    sumA = sumA * 700 / denomA;
    if (sumA > 700) sumA = 700;
    sumB = sumB * 700 / denomB;
    if (sumB > 700) sumB = 700;
    left = left * 300 / 255;
    if (left > 300) left = 300;
    right = right * 300 / 255;
    if (right > 300) right = 300;
    sumC = sumC * 700 / denomC;
    if (sumC > 700) sumC = 700;
    sumB += left;
    sumC += right;
    Sub *sub = &obj->sub;
    sub->out[0] = func_00468BC8(D_00623E48.tone[0].base, D_00623E48.tone[0].range, sumA + left);
    sub->out[1] = func_00468BC8(D_00623E48.tone[1].base, D_00623E48.tone[1].range, sumB);
    sub->out[2] = func_00468BC8(D_00623E48.tone[2].base, D_00623E48.tone[2].range, sumC);
}
