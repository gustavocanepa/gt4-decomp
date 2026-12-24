/* compiler: ee-gcc2.96-no-strict-aliasing */
/* D212 ruling: OPEN, owner policy question. With the two-asm load_u32 helper (lwl/lwr on memory
 * operands, both asm marked __asm__ volatile) and load + bc + ec, the function MATCHES (177 of 177; work/r308/1c70_vol_EVIDENCE.cpp). The volatile only acts as a sched1/sched2 barrier that
 * keeps source order, which the rules reject as barrier pinning, so it is not used; this file
 * keeps the non-volatile form. */
/* NOT MATCHING: 8 of 177 instructions differ. Not part of the build.
 * D131: func_00577F80 (the retry wait in the search loop) declared throw(), as the unit knew it
 * cannot throw (tools/tu_context.py search): 10 -> 8. */
/* Opens an entry by name or by path and fills in its size. D68: the unaligned size at entry+2 is
 * read through a packed struct (no asm) and added as load + (bc + ec) (12 with the old two-asm
 * lwl/lwr helper; load + bc + ec 50). Left: retail keeps e + 2 in a register (addiu in the search
 * loop's delay slot, lwl 3 / lwr 0 off it) where combine folds the +2 into the offsets here, issues
 * the pair before the s->bc / s->ec loads, and adds bc before ec. */
struct VEntry {
    short delta;
    short index;
    int (*fn)(void *);
};

struct Obj {
    VEntry *vtbl;
    int a;
    int b;
    int fC;
};

struct Pool {
    unsigned int blockSize;
    char *start;
    unsigned int size;
    int count;
};

struct Info {
    int f0;
    int f4;
    unsigned int size;
};

struct U32 { unsigned int v; } __attribute__((packed));
static inline unsigned int load_u32(const unsigned char *p) { return ((const U32 *)p)->v; }

struct Self {
    char pad0[0xA8];
    const char *a8;
    int ac;
    int b0;
    const char *b4;
    unsigned int b8;
    int bc;
    char padC0[4];
    Obj obj;
    Pool pool;
    char padE4[8];
    int ec;
};

extern "C" void func_004B16D8(Self *);
extern "C" char *func_00549130(const char *, int, void *);
extern "C" void func_00577F80(void) throw();
extern "C" void func_00548640(void *, unsigned int, unsigned int, int);
extern "C" char *func_004AC430(unsigned int, int);
extern "C" void func_004B3840(Obj *, char *, unsigned int);
extern "C" unsigned int func_004B3BD8(unsigned int, int);
extern "C" char *func_00578CB0(unsigned int);
extern "C" void func_004B3BE8(Pool *, int, char *, unsigned int);
extern "C" unsigned int func_0057F260(const char *);
extern "C" void *func_005A4724(void *, const void *, unsigned int);
extern "C" int func_00550D28(int, int, int, char *);
extern "C" void func_00550D88(int, void *, unsigned int);
extern "C" void func_00550E90(int);

static inline void finish(Obj *obj, Pool *pool, char *mem, unsigned int size)
{
    func_004B3840(obj, mem, size);
    VEntry *e = &obj->vtbl[2];
    int v = e->fn((char *)obj + e->delta);
    unsigned int n = func_004B3BD8(pool->blockSize, 8);
    func_004B3BE8(pool, v, func_00578CB0(n), n);
}

extern "C" void func_004B1C70(Self *s)
{
    char buf[0x80];
    char info[0x10];

    func_004B16D8(s);
    if (s->b0 != 0) {
        Info *hdr = (Info *)((unsigned int)(buf + 0x3F) & ~0x3F);
        const char *name = s->b4;
        char *e;
        while ((e = func_00549130(name, s->ec, info)) == 0)
            func_00577F80();
        s->b8 = load_u32((const unsigned char *)e + 2) + (s->bc + s->ec);
        Obj *obj = &s->obj;
        Pool *pool = &s->pool;
        func_00548640(hdr, s->b8, 0x40, 1);
        unsigned int size = (hdr->size + 0x3F) & ~0x3F;
        char *mem = func_004AC430(size, 1);
        func_00548640(mem, s->b8, size, 1);
        finish(obj, pool, mem, size);
    } else {
        Info *hdr = (Info *)((unsigned int)(buf + 0x3F) & ~0x3F);
        unsigned int a = func_0057F260(s->a8);
        unsigned int b = func_0057F260(s->b4);
        char *path = (char *)__builtin_alloca(a + b + 2);
        func_005A4724(path, s->a8, a);
        if (path[a - 1] != '/')
            path[a++] = '/';
        func_005A4724(path + a, s->b4, b + 1);
        Obj *obj = &s->obj;
        Pool *pool = &s->pool;
        s->b8 = s->bc;
        int h = func_00550D28(s->b8 << 11, 0x7FFFFFFF, 0x8000, path);
        func_00550D88(h, hdr, 0x40);
        func_00550E90(h);
        unsigned int size = (hdr->size + 0x7FF) & ~0x7FF;
        char *mem = func_004AC430(size, 1);
        int h2 = func_00550D28(s->b8 << 11, 0x7FFFFFFF, 0x8000, path);
        func_00550D88(h2, mem, size);
        func_00550E90(h2);
        finish(obj, pool, mem, size);
    }
}
