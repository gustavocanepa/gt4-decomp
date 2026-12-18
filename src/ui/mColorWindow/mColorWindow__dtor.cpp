#include "types.h"

struct Vec {
    char pad[4];
    char *start;
    char *finish;
    char *eos;
};

extern "C" void func_00105280(void *, s32);
extern "C" void func_00203118(void *, s32);
extern "C" void mComposite__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);
extern "C" const char **MColor__tf(void);

extern void *mColorWindow__vtable;

extern "C" void mColorWindow__dtor(char *self, s32 deleteFlags) {
    Vec *v = (Vec *)(self + 0xB0);
    char *p;
    char *e;
    char *s;
    s32 n;
    char *sp[4];
    *(void **)(self + 4) = &mColorWindow__vtable;
    func_00105280(self + 0xC4, 2);
    s = v->start;
    e = v->finish;
    p = s;
    sp[0] = s;
    if (s != e) {
        do {
            char *q = p;
            p += 0x10;
            func_00203118(q, 2);
        } while (p != e);
        s = v->start;
    }
    n = (v->eos - s) >> 4;
    if (s != 0) {
        func_00326798(s, n << 4, 4, *MColor__tf());
    }
    mComposite__dtor(self, 0);
    if (deleteFlags & 1) {
        func_00326798(self, 0x100, 4, "RefCounter");
    }
}
