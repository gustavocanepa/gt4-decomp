/* Calls IfWidget__structor_0(a0); when bit 0x10 of a0->0xE8 is set, passes basic_string<char>(hModule__getName(a0)) to virtual entry 0x38 of a1; then releases a0->0xC8 (RefCounter__releaseWeak) and clears it (bastring.h: default ctor = nilRep.grab(), (const char *) ctor = grab + assign(s, strlen(s)), copy ctor = rep()->grab(), dtor = rep()->release() -> adhoc__deallocateAligned(p, sizeof(Rep) + res, 4, heap name)) */
typedef unsigned int u32;
typedef int s32;

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; };
struct Heap { const char *name; };

extern StringRep D_00659FA8;

extern "C" char *func_005C2560(StringRep *r);
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);
extern "C" u32 func_0057F260(const char *s);
extern "C" Heap *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, u32 n, u32 align, const char *name);
struct VEntry { short delta; short index; void (*fn)(void *self, String *s); };
struct Obj { s32 x; VEntry *vtbl; };
extern "C" void IfWidget__structor_0(void *a);
extern "C" const char *hModule__getName(void *a);
extern "C" void RefCounter__releaseWeak(void *a);

static inline char *grab(StringRep *r) {
    if (r->selfish)
        return func_005C2560(r);
    ++r->ref;
    return (char *)(r + 1);
}

static inline String &assign(String *str, const char *s, u32 n) {
    return *func_005C2630(str, 0, (u32)-1, s, n);
}

static inline String &assign(String *str, const char *s) {
    return assign(str, s, func_0057F260(s));
}

static inline void construct(String *str, const char *s, u32 n) {
    str->dat = grab(&D_00659FA8);
    assign(str, s, n);
}

static inline void construct(String *str, const char *s) {
    str->dat = grab(&D_00659FA8);
    assign(str, s);
}

static inline void construct(String *str) {
    str->dat = grab(&D_00659FA8);
}

static inline StringRep *rep(const String *str) { return (StringRep *)str->dat - 1; }
static inline void copy(String *str, const String *src) { str->dat = grab(rep(src)); }
static inline void deallocate(void *p, u32 n) { adhoc__deallocateAligned(p, n, 4, typeInfo__Char()->name); }
static inline void rep_delete(void *ptr) { deallocate(ptr, sizeof(StringRep) + ((StringRep *)ptr)->res); }
static inline void release(StringRep *r) { if (--r->ref == 0) rep_delete(r); }
static inline void destroy(String *str) { release(rep(str)); }

extern "C" void mRootWindow__virtual_64(char *a0, Obj *a1) {
    IfWidget__structor_0(a0);
    void **slot = (void **)(a0 + 0xC8);
    if (*(s32 *)(a0 + 0xE8) & 0x10) {
        String s;
        construct(&s, hModule__getName(a0));
        VEntry *e = a1->vtbl + 0x38;
        e->fn((char *)a1 + e->delta, &s);
        destroy(&s);
    }
    if (*slot)
        RefCounter__releaseWeak(*slot);
    *slot = 0;
}
