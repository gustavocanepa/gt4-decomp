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
typedef unsigned int u32;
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

extern "C" void hStringHandle__destroy(void *arg0, int arg1) throw();
extern "C" void hString__allocateHandle(void *a, void *b);
extern "C" void *func_005CB368(void *str, u32 pos, u32 n1, u32 n2, char c);
extern "C" u32 func_005F00D0(const void *str, const char *s, u32 pos, u32 n);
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

extern "C" void hString__op_sub(void *self, s32 *out, void **objA, void *a3, void **objB) {
    s32 newVal;
    s32 oldVal;
    Str sA;
    Str sB;
    VEntry *e1 = &((VObj *)*objA)->vtbl[3];
    ((void (*)(Str *, void *))e1->fn)(&sA, (char *)*objA + e1->delta);
    VEntry *e2 = &((VObj *)*objB)->vtbl[3];
    Str *pb = &sB;
    ((void (*)(Str *, void *))e2->fn)(pb, (char *)*objB + e2->delta);
    u32 idx = func_005F00D0(&sA, pb->p, 0, ((Rep *)pb->p)[-1].len);
    if (idx == (u32)-1) {
        if (out != (s32 *)objA) {
            newVal = *(s32 *)objA;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *out;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *out = newVal;
        }
    } else {
        void *r = func_005CB368(&sA, idx, ((Rep *)pb->p)[-1].len, 0, 0);
        Val tmp;
        Val *pt = &tmp;
        hString__allocateHandle(pt, r);
        if (out != &pt->p) {
            newVal = pt->p;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *out;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *out = newVal;
        }
        hStringHandle__destroy(pt, 2);
    }
    {
        Rep *q = ((Rep *)pb->p) - 1;
        q->release();
    }
    {
        Rep *q = ((Rep *)sA.p) - 1;
        q->release();
    }
}
