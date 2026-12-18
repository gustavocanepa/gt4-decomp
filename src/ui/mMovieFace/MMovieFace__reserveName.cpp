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

struct SS {
    char *p;
    s32 pad[3];
};

extern "C" void mMovieFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mMovieFaceHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *src);

extern "C" void MMovieFace__reserveName(void *arg0, void *arg1, s32 arg2, void *arg3) {
    SS ss;
    SS tmp;
    mMovieFace__initHandleFromCast(&ss, arg1);
    s32 *fld = (s32 *)((char *)ss.p + 0xF0);
    SS *pt = &tmp;
    hString__initHandleFromCast(pt, arg3);
    u8 *s3 = adhoc__add0x10ToInput_00314920((u8 *)pt->p);
    if ((void *)s3 != (void *)fld) {
        {
            Rep *q = (Rep *)(*fld - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        {
            s32 p = *(s32 *)s3;
            Rep *r = (Rep *)(p - 0x10);
            s32 d = p;
            if (r->sel != 0) {
                d = (s32)func_005C2560(r);
            } else {
                r->ref++;
            }
            *fld = d;
        }
    }
    hStringHandle__destroy(pt, 2);
    mMovieFaceHandle__destroy(&ss, 2);
}
