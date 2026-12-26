/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Loads the file's header and body into a newly allocated buffer and sets up the object and its
 * block pool. With b0 set it waits until the named entry is found in the archive and reads from
 * the entry's offset plus bc and ec; otherwise it joins the directory a8 and name b4 into a path
 * (adding '/' when needed) and reads the file through a stream handle from sector bc. */
#include "disc_record.h"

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

struct Self {
    char pad0[0xA8];
    const char *a8;
    int ac;
    int b0;
    signed char *b4;
    unsigned int b8;
    int bc;
    char padC0[4];
    Obj obj;
    Pool pool;
    char padE4[8];
    int ec;
};

extern "C" void func_004B16D8(Self *);
extern "C" DirectoryRecord *func_00549130(signed char *path, unsigned base, unsigned *volumeSize);
extern "C" void func_00577F80(void);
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
    unsigned volumeSize;

    func_004B16D8(s);
    if (s->b0 != 0) {
        Info *hdr = (Info *)((unsigned int)(buf + 0x3F) & ~0x3F);
        signed char *name = s->b4;
        DirectoryRecord *entry;
        while ((entry = func_00549130(name, s->ec, &volumeSize)) == 0)
            func_00577F80();
        unsigned int extent;
        READ_LE32(extent, *entry, extent);
        s->b8 = extent + s->bc + s->ec;
        func_00548640(hdr, s->b8, 0x40, 1);
        unsigned int size = (hdr->size + 0x3F) & ~0x3F;
        char *mem = func_004AC430(size, 1);
        func_00548640(mem, s->b8, size, 1);
        finish(&s->obj, &s->pool, mem, size);
    } else {
        Info *hdr = (Info *)((unsigned int)(buf + 0x3F) & ~0x3F);
        unsigned int a = func_0057F260(s->a8);
        unsigned int b = func_0057F260((const char *)s->b4);
        char *path = (char *)__builtin_alloca(a + b + 2);
        func_005A4724(path, s->a8, a);
        if (path[a - 1] != '/')
            path[a++] = '/';
        func_005A4724(path + a, s->b4, b + 1);
        s->b8 = s->bc;
        int h = func_00550D28(s->b8 << 11, 0x7FFFFFFF, 0x8000, path);
        func_00550D88(h, hdr, 0x40);
        func_00550E90(h);
        unsigned int size = (hdr->size + 0x7FF) & ~0x7FF;
        char *mem = func_004AC430(size, 1);
        int h2 = func_00550D28(s->b8 << 11, 0x7FFFFFFF, 0x8000, path);
        func_00550D88(h2, mem, size);
        func_00550E90(h2);
        finish(&s->obj, &s->pool, mem, size);
    }
}
