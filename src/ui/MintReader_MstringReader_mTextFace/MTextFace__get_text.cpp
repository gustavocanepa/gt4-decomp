#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct Handle {
    void *p;
    char pad[0xC];
};

extern "C" void mTextFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mTextFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00245240(Str *ret, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MTextFace__get_text(void **arg0, void *arg1) {
    Handle o;
    Handle h;
    Str s;
    Str *ps;
    Handle *ph;

    mTextFace__initHandleFromCast(&o, arg1);
    ps = &s;
    func_00245240(ps, o.p);
    ph = &h;
    hString__allocateHandle(ph, ps);
    if ((void *)arg0 != (void *)ph) {
        void *p = ph->p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = p;
    }
    hStringHandle__destroy(ph, 2);
    str_release(ps);
    mTextFaceHandle__destroy(&o, 2);
}
