#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; char pad[0xC]; };
struct S00659988 { const char *name; };

struct Item {
    char name[0x64];
    char s64[0x64];
    s32 iC8;
    char sCC[0x20];
    char sEC[0x20];
    s32 i10C;
    char s110[0x14];
    const char *p124;
    u32 n128;
    const char *p12C;
    u32 n130;
};

extern StringRep D_00659FA8;
extern char D_00645570[];

extern "C" char *func_005C2560(StringRep *r);
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);
extern "C" u32 func_0057F260(const char *s) throw();
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_001F1368(void *) throw();
extern void mUpdateContext__Sync(int);
extern "C" void hArrayHandle__initRetained(Handle *, int *);
extern "C" Handle *hArray__allocateHandle_002EFBF0(Handle *);
extern "C" void func_002EEEB0(Handle *, void *, Handle *);
extern "C" void RefHandle__destroy_00309378(Handle *, int);
extern "C" void hArrayHandle__destroy(Handle *, int);
extern "C" void hArrayHandle__copyRetained(Handle *, Handle *);
extern "C" void HInt__dtor(Handle *, int);
extern "C" void hString__allocateHandle(Handle *, String *);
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


struct Info { char pad[8]; char name[0x64]; const char *data; u32 len; };
extern "C" s32 func_004F72A8(void *);
extern "C" Info *network__readWordAt0x5A8Plus0x1D8_004F7310(void *);
extern "C" Handle *func_001F8560(Handle *ret, void *ctx) {
    Handle row;
    Handle tmp;
    Handle v;
    String s1;
    Handle v2;
    String s2;
    int zero;
    while (!func_004F72A8(D_00645570)) mUpdateContext__Sync(1);
    if (!func_001F1368(ctx)) {
        zero = 0;
        hArrayHandle__initRetained(ret, &zero);
    } else {
        Info *it = network__readWordAt0x5A8Plus0x1D8_004F7310(D_00645570);
        hArray__allocateHandle_002EFBF0(&row);
        Handle *ptmp = &tmp;
        { void *a = get(&row); construct(&s1, it->name); add_str(a, &s1, &v, ptmp); }
        { void *a = get(&row); construct(&s2, it->data, it->len); add_str(a, &s2, &v2, ptmp); }
        hArrayHandle__copyRetained(ret, &row);
        hArrayHandle__destroy(&row, 2);
    }
    return ret;
}
