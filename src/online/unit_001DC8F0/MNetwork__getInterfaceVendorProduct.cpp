#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; char pad[0xC]; };
struct S00659988 { const char *name; };



extern StringRep D_00659FA8;

extern "C" char *func_005C2560(StringRep *r);
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);
extern "C" u32 func_0057F260(const char *s) throw();
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_001F1368(void *) throw();
extern void mUpdateContext__Sync(int);
extern "C" s32 func_001F1368(void *) throw();
extern void mUpdateContext__Sync(int);
extern "C" void hArray__allocateHandle_002EFBF0(Handle *);
extern "C" void func_002EEEB0(Handle *, void *, Handle *);
extern "C" void RefHandle__destroy_00309378(Handle *, int);
extern "C" void hArrayHandle__destroy(Handle *, int);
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




extern "C" void mNetwork__initHandleFromCast(Handle *, void *) throw();
extern "C" void mNetworkHandle__destroy(Handle *, int) throw();
extern "C" void hInt__initHandleFromCast(Handle *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" int online__passAddress0x645440AsArg0_001F1518(void *, int, char *, int);
extern "C" int online__passAddress0x645440AsArg0_001F1538(void *, int, char *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void MNetwork__getInterfaceVendorProduct(Handle *dst, void *arg1, int n, void *arg3) {
    Handle network;
    Handle id;
    char buf[0x100];
    Handle row;
    Handle tmp;
    Handle v;
    String s;
    Handle v2;
    String s2;
    if (n > 0) {
        mNetwork__initHandleFromCast(&network, arg1);
        Handle *pid = &id;
        hInt__initHandleFromCast(pid, arg3);
        Handle *prow = &row;
        hArray__allocateHandle_002EFBF0(prow);
        { void *net = get(&network); online__passAddress0x645440AsArg0_001F1518(net, adhoc__readWordAt0x10_002FE250(get(pid)), buf, 0x100); }
        Handle *ptmp = &tmp;
        { void *p = get(prow); construct(&s, buf); add_str(p, &s, &v, ptmp); }
        { void *net = get(&network); online__passAddress0x645440AsArg0_001F1538(net, adhoc__readWordAt0x10_002FE250(get(pid)), buf, 0x100); }
        { void *p = get(prow); construct(&s2, buf); add_str(p, &s2, &v2, ptmp); }
        if (dst != prow) {
            void *p = get(prow);
            if (p) RefCounter__retain(p);
            void *old = get(dst);
            if (old) RefCounter__release(old);
            dst->p = p;
        }
        hArrayHandle__destroy(prow, 2);
        HInt__dtor(pid, 2);
        mNetworkHandle__destroy(&network, 2);
    }
}
