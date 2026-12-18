#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, const char *);
};

struct VObj {
    char pad0[4];
    char *vtbl;
};

extern char D_006984E0[];

extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);

extern "C" void MRenderContext__shotScreen(void *arg0, void *arg1, s32 arg2, void *arg3) {
    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];
        s32 *p_s2;
        mRenderContext__initHandleFromCast(buf0, arg1);
        p_s2 = buf1;
        hString__initHandleFromCast(p_s2, arg3);
        VObj *o = (VObj *)buf0[0];
        VEntry *e = (VEntry *)(o->vtbl + 0x258);
        char *self = (char *)o + e->delta;
        Str *s = (Str *)adhoc__add0x10ToInput_00314920((u8 *)p_s2[0]);
        const char *v = D_006984E0;
        s32 len = ((Rep *)s->p)[-1].len;
        if (len != 0) {
            s->p[len] = 0;
            v = s->p;
        }
        e->fn(self, v);
        hStringHandle__destroy(p_s2, 2);
        mRenderContextHandle__destroy(buf0, 2);
    }
}
