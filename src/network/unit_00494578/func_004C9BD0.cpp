/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Parsed { const u8 *data; u32 size; u16 a; u16 hi; u16 lo; u8 flag; };
extern "C" int func_004C92D8(const u8 *, const u8 *, u32);
extern char D_006BA2C0[];
/* The masks stay on BOTH words in the source: the first word's fold away in combine, the second
   word's reuse the first word's mask registers (cse), which combine cannot see across blocks. */
#define BE32(p) ((((p)[0] << 24) & 0xFF000000) | (((p)[1] << 16) & 0xFF0000) | (((p)[2] << 8) & 0xFF00) | ((p)[3] & 0xFF))
extern "C" int func_004C9BD0(Parsed *out, const u8 *in, int base) {
    int err = 0x80004475;
    u32 size = BE32(in + 0xC);
    out->size = size;
    if (size < 9) return err;
    out->data = in + base + 0xC;
    if (func_004C92D8(out->data, (const u8 *)D_006BA2C0, 4) != 0) return 0x80004475;
    int r = func_004C92D8(out->data + out->size - 4, (const u8 *)D_006BA2C0, 4);
    if (r != 0) return 0x80004475;
    out->data = out->data + 4;
    out->size = out->size - 8;
    u16 a = in[0x13] | (in[0x12] << 8);
    out->a = a;
    if (a >= 0x801) return 0x80004475;
    u32 b = BE32(in + 0x14);
    u32 hi = b >> 16;
    out->lo = b;
    out->hi = hi;
    if (hi >= 0x401) return 0x80004475;
    if ((u32)(b & 0xFFFF) >= 0x401) return 0x80004475;
    out->flag = in[0x1B];
    return r;
}
