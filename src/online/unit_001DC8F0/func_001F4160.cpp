#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; char pad[0xC]; };
struct S00659988 { const char *name; };



extern StringRep D_00659FA8;
extern char D_00645570[];

extern "C" char *func_005C2560(StringRep *r);
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);
extern "C" u32 func_0057F260(const char *s);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_004F55E0(void *, s32, s32);
extern "C" char *func_004F5668(void *, s32);
extern "C" s32 func_001F1368(void *);
extern void mUpdateContext__Sync(int);
extern "C" s32 func_001F1368(void *);
extern void mUpdateContext__Sync(int);
extern "C" void hArrayHandle__initRetained(Handle *, int *);
extern "C" Handle *hArray__allocateHandle_002EFBF0(Handle *);
extern "C" void func_002EEEB0(Handle *, void *, Handle *);
extern "C" void RefHandle__destroy_00309378(Handle *, int);
extern "C" void hArrayHandle__destroy(Handle *, int);
extern "C" void hArrayHandle__copyRetained(Handle *, Handle *);
extern "C" void adhoc__boxInt(Handle *, int);
extern "C" void HInt__dtor(Handle *, int);
extern "C" Handle *hString__allocateHandle(Handle *, String *);
extern "C" void hStringHandle__destroy(Handle *, int);

static inline char *grab(StringRep *r) {
    if (r->selfish)
        return func_005C2560(r);
    ++r->ref;
    return (char *)(r + 1);
}

static inline String &assign(String *str, const char *s, u32 n) {
    return *func_005C2630(str, 0, (u32)-1, s, n);
}

static inline void construct(String *str, const char *s) {
    str->dat = grab(&D_00659FA8);
    assign(str, s, func_0057F260(s));
}

static inline void construct(String *str, const char *s, u32 n) {
    str->dat = grab(&D_00659FA8);
    assign(str, s, n);
}

static inline void release(String *s) {
    StringRep *q = (StringRep *)(s->dat - 0x10);
    if (--q->ref == 0) {
        s32 size = q->res + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}




static inline void *get(Handle *h) { return h->p; }
static inline void add_str(void *a, String *s, Handle *v, Handle *tmp) {
    hString__allocateHandle(v, s);
    func_002EEEB0(tmp, a, v);
    RefHandle__destroy_00309378(tmp, 2);
    hStringHandle__destroy(v, 2);
    release(s);
}
static inline void add_int(void *a, Handle *v, Handle *tmp) {
    func_002EEEB0(tmp, a, v);
    RefHandle__destroy_00309378(tmp, 2);
    HInt__dtor(v, 2);
}


extern "C" Handle *func_001F4160(Handle *ret, void *ctx, s32 a, s32 b) {
    Handle list;
    Handle row;
    Handle tmp;
    Handle v;
    Handle v2;
    Handle v3;
    Handle v4;
    Handle v5;
    Handle v6;
    Handle v7;
    String s1;
    String s2;
    int zero;
    int count;
    int i;

    while (!func_004F55E0(D_00645570, a, b))
        mUpdateContext__Sync(1);
    if (!func_001F1368(ctx)) {
        zero = 0;
        hArrayHandle__initRetained(ret, &zero);
        return ret;
    }
    hArray__allocateHandle_002EFBF0(&list);
    count = *(int *)(*(char **)(D_00645570 + 0x5A8) + 0x5B30);
    for (i = 0; i < count; i++) {
        char *e = func_004F5668(D_00645570, i);
        hArray__allocateHandle_002EFBF0(&row);
        Handle *ptmp = &tmp;
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x1C)); add_int(p, &v, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v2, *(unsigned short *)(e + 0x20)); add_int(p, &v2, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v3, *(unsigned short *)(e + 0x22)); add_int(p, &v3, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v4, *(unsigned short *)(e + 0x24)); add_int(p, &v4, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v5, *(s32 *)(e + 0x28)); add_int(p, &v5, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v6, *(s32 *)(e + 0x2C)); add_int(p, &v6, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v7, *(s32 *)(e + 0x30)); add_int(p, &v7, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x34)); add_int(p, &v, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x38)); add_int(p, &v, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x3C)); add_int(p, &v, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x40)); add_int(p, &v, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x44)); add_int(p, &v, ptmp); }
        { void *p = get(&row); adhoc__boxInt(&v, *(s32 *)(e + 0x48)); add_int(p, &v, ptmp); }
        { void *p = get(&row); construct(&s1, e + 0x4C); add_str(p, &s1, &v, ptmp); }
        { void *p = get(&row); construct(&s2, e + 0x8C, 0x100); add_str(p, &s2, &v, ptmp); }
        func_002EEEB0(ptmp, list.p, &row);
        RefHandle__destroy_00309378(ptmp, 2);
        hArrayHandle__destroy(&row, 2);
    }
    hArrayHandle__copyRetained(ret, &list);
    hArrayHandle__destroy(&list, 2);
    return ret;
}
