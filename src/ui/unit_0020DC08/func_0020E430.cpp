#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void ui__dispatchVtableEntry54Via0x8(void *);
extern "C" void hFileIOHandle__destroy(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" struct S00659988 *typeInfo__Int(void);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void func_005C1628(void *) throw();

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void func_0020E430(void *arg0, s32 arg1) {
    char *o = (char *)arg0;
    volatile s32 tmp[4];
    char *v1;
    char *begin;
    s32 n;

    ui__dispatchVtableEntry54Via0x8(arg0);

    v1 = o + 0x10;
    begin = *(char **)(v1 + 0x4);
    n = (*(s32 *)(v1 + 0xC) - (s32)begin) >> 2;
    *(volatile s32 *)&tmp[0] = (s32)begin;
    if (begin != 0) {
        adhoc__deallocateAligned(begin, n << 2, 4, typeInfo__Int()->name);
    }

    str_release((Str *)(o + 0xC));

    hFileIOHandle__destroy(o + 8, 2);

    str_release((Str *)o);

    if (arg1 & 1) {
        func_005C1628(arg0);
    }
}
