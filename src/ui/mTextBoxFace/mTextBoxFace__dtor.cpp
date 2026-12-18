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

extern char mTextBoxFace__vtable[];
extern char D_0069D188[];

extern "C" void mPipeHandle__initRetained(void *, s32 *);
extern "C" void mPipeHandle__destroy(void *, s32);
extern "C" void ui__destroyAndDeleteIfOwned(void *, s32);
extern "C" void mScrollable__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_rel(char *p) {
    Rep *q = (Rep *)(p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void mTextBoxFace__dtor(char *self, s32 deleteFlags) {
    s32 buf0[4];
    s32 v;
    s32 newVal;
    s32 oldVal;
    s32 *dst;
    s32 *s2;
    s32 *s4;

    dst = (s32 *)(self + 0xBC);
    *(char **)(self + 4) = mTextBoxFace__vtable;
    v = 0;
    mPipeHandle__initRetained(buf0, &v);
    if (dst != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = dst[0];
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        dst[0] = newVal;
    }
    mPipeHandle__destroy(buf0, 2);
    if (self != (char *)-0x12C) {
        s2 = (s32 *)(self + 0x32C);
        s4 = (s32 *)(self + 0x12C);
        if (s4 != s2) {
            do {
                s2 -= 1;
                str_rel((char *)*s2);
            } while (s4 != s2);
        }
    }
    ui__destroyAndDeleteIfOwned(self + 0x100, 2);
    s2 = (s32 *)(self + 0xC0);
    str_rel(*(char **)(self + 0xD0));
    ui__destroyAndDeleteIfOwned(s2, 2);
    mPipeHandle__destroy(dst, 2);
    mScrollable__dtor(self, 0);
    if (deleteFlags & 1) {
        adhoc__deallocateAligned(self, 0x3C8, 4, D_0069D188);
    }
}
