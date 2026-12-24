/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 14 of 146 instructions differ (11 when aligned). Not part of the build. */
/* D359 (prototype sweep): func_001CBEB0 returns its matched by-value KeyValue struct (the slot read from .value); equal count. */
/*
 * Memory card: pick the first free save slot number (0..998). The device lists the directory
 * 16 entries at a time (virtual getdir at vtable +0x68, as in GT4MC__DeviceDemo__getdir); each
 * entry name holds a slot number (func_001CBEB0 parses it into the upper word), which is marked
 * in a 999-bit map; the first clear bit becomes the slot field (17 bits at bit 32) of *out,
 * which is then handed to func_001CD8A0 with the kind from self's virtual +0xC8.
 *
 * What decides the shape: the per-page loop as `for (j = 0; j < n; j++)` over list[j].name
 * (loop.c's strength reduction and counter reversal give retail's order of the hoisted 0x1FFFF
 * and 1 before the name pointer and count); `(u32)k >> 3` (srl); the slot as a separate `long v`
 * copy clamped with `if (v >= 999) v = 0` (movz) and stored with an explicit 64-bit mask.
 *
 * Open: in the final block retail gives the slti flag $a1 and the 0x1FFFF00000000 mask $v1
 * (here $v1 and $a1), and sched2 then issues the slti before the constants. Local-alloc extends
 * lifetimes by one insn (fake_birth/fake_death) and ranks by refs/length: the mask would need
 * to be allocated before the flag, i.e. the movz (flag's death) issued after the mask constant
 * in sched1. 108 store/compare/type forms and 16 i/v type pairs stay at 14.
 */
typedef int s32;
typedef unsigned int u32;
typedef unsigned long u64;

struct Entry {
    char pad0[0x1C];
    char name[0x24];
};
struct SlotId {
    u64 lo : 32;
    u64 slot : 17;
    u64 hi : 15;
};
struct VE { short delta; short idx; s32 (*fn)(...); };

extern "C" void func_001CD580(char *buf, int c);
extern "C" void *func_005A48D8(void *dst, s32 c, u32 n);
struct KeyValue { long value; };
extern "C" KeyValue func_001CBEB0(void *name);
extern "C" void func_001CD8A0(SlotId id, s32 kind, char *out);

static inline VE *ventry(void *obj, int vptr, int off)
{
    return (VE *)(*(char **)((char *)obj + vptr) + off);
}

extern "C" s32 func_001CD5F8(char *self, char *dev, SlotId *out)
{
    char path[0x30];
    unsigned char used[0x80];
    Entry list[16];

    VE *e = ventry(self, 0x4C, 0xC8);
    func_001CD580(path, e->fn(self + e->delta));
    func_005A48D8(used, 0, 0x7D);
    used[0x7C] = 0;
    s32 start = 0;
    s32 n;
    do {
        VE *g = ventry(dev, 0, 0x68);
        n = g->fn(dev + g->delta, path, list, start, 16);
        VE *b = ventry(dev, 0, 0x28);
        if (b->fn(dev + b->delta)) return 0;
        for (s32 j = 0; j < n; j++) {
            s32 k = (s32)(func_001CBEB0(list[j].name).value >> 32) & 0x1FFFF;
            if (k < 999) used[(u32)k >> 3] |= 1 << (k & 7);
        }
        start += n;
    } while (n >= 16);
    s32 i = 0;
    while (used[i] == 0xFF) i++;
    s32 bits = used[i];
    i <<= 3;
    while (bits & 1) {
        bits >>= 1;
        i++;
    }
    long v = i;
    if (v >= 999) v = 0;
    *(u64 *)out = (*(u64 *)out & 0xFFFE0000FFFFFFFFul) | ((v << 32) & 0x0001FFFF00000000ul);
    VE *f = ventry(self, 0x4C, 0xC8);
    func_001CD8A0(*out, f->fn(self + f->delta), self + 0x24);
    return 1;
}
