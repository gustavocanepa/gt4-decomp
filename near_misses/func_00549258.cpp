/* NOT MATCHING: 10 of 28 instructions differ. Not part of the build. */
typedef unsigned char u8;
typedef unsigned int u32;
void *memcpy(void *, const void *, unsigned int);
struct Range { u32 start; u32 size; };
struct PackedU32 { u32 v; } __attribute__((packed));
extern "C" u8 *func_00549130(void *a, u32 base, int c);
static inline u32 read32(const u8 *p) { return ((const PackedU32 *)p)->v; }

extern "C" int func_00549258(void *a, Range *out, u32 base) {
    u8 *e;
    out->start = 0;
    out->size = 0;
    e = func_00549130(a, base, 0);
    if (e != 0) {
        out->start = read32(e + 2) + base;
        out->size = read32(e + 10);
        return 1;
    }
    return 0;
}
