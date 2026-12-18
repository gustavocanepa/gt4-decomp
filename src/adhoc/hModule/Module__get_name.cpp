#include "types.h"

struct Heap { const char *name; };

extern "C" Heap *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *ptr, int size, int align, const char *name);
extern "C" u32 func_0057F260(const char *s) throw();

struct Rep {
    u32 len;
    u32 res;
    u32 ref;
    u32 selfish;
    char *data() { return (char *)(this + 1); }
    inline char *grab();
    static void operator delete(void *p, u32 n) { adhoc__deallocateAligned(p, n, 4, typeInfo__Char()->name); }
    void release() {
        if (--ref == 0)
            operator delete(this, sizeof(Rep) + res);
    }
};

extern "C" char *func_005C2560(Rep *r);
extern Rep D_00659FA8;

inline char *Rep::grab() {
    if (selfish)
        return func_005C2560(this);
    ++ref;
    return data();
}

struct String;
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);

struct String {
    char *dat;
    char pad[0xC];
    Rep *rep() const { return (Rep *)dat - 1; }
    String() : dat(D_00659FA8.grab()) {}
    String(const String &str) : dat(str.rep()->grab()) {}
    ~String() { rep()->release(); }
    u32 length() const { return rep()->len; }
    String &replace(u32 pos, u32 n1, const char *s, u32 n2) { return *func_005C2630(this, pos, n1, s, n2); }
    String &append(const char *s, u32 n) { return replace(length(), 0, s, n); }
    String &append(const char *s) { return append(s, func_0057F260(s)); }
    String &assign(const char *s, u32 n) { return replace(0, (u32)-1, s, n); }
    String &assign(const char *s) { return assign(s, func_0057F260(s)); }
    String &operator=(const char *s) { return assign(s); }
    String &operator=(const String &str) {
        if (&str != this) {
            rep()->release();
            dat = str.rep()->grab();
        }
        return *this;
    }
};

inline String operator+(const String &lhs, const char *rhs) {
    String str(lhs);
    str.append(rhs);
    return str;
}


typedef int s32;
typedef unsigned char u8;
struct VEntry {
    short delta;
    short index;
    void *fn;
};
struct VObj {
    char pad0[4];
    VEntry *vtbl;
};

extern "C" void hModule__initHandleFromCast(void *arg0) throw();
extern "C" void hModuleHandle__destroy(void *arg0, int arg1) throw();
extern "C" const char *hModule__getName(void *node);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(s32 arg0);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

struct H {
    void *p;
    char pad[12];
};
struct Val {
    s32 p;
    char pad[12];
};
struct Str {
    char *p;
    char pad[0xC];
};

extern "C" void Module__get_name(s32 *arg0, s32 arg1, s32 mode, void *arg3) {
    s32 newVal;
    s32 oldVal;
    H h;
    if (mode == 0) {
        Val v;
        Str s;
        hModule__initHandleFromCast(&h);
        Str *ps = &s;
        const char *name = hModule__getName(h.p);
        {
            Rep *r = &D_00659FA8;
            char *d;
            if (r->selfish != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            ps->p = d;
            func_005C2630((String *)ps, 0, -1, name, func_0057F260(name));
        }
        Val *pv = &v;
        hString__allocateHandle(pv, ps);
        if (arg0 != &pv->p) {
            newVal = pv->p;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(pv, 2);
        {
            Rep *q = ((Rep *)ps->p) - 1;
            q->release();
        }
        hModuleHandle__destroy(&h, 2);
    } else if (mode == 1) {
        Val v;
        hModule__initHandleFromCast(&h);
        Val *pv = &v;
        hString__initHandleFromCast(pv, arg3);
        void *o = h.p;
        VEntry *e = &((VObj *)o)->vtbl[50];
        char *rcv = (char *)o + e->delta;
        u8 *a1 = adhoc__add0x10ToInput_00314920(pv->p);
        ((void (*)(void *, u8 *))e->fn)(rcv, a1);
        hStringHandle__destroy(pv, 2);
        hModuleHandle__destroy(&h, 2);
    }
}
