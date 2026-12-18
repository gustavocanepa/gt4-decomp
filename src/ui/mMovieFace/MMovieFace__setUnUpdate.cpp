#include "types.h"

struct S {
    char pad0[0x15C];
    s32 unk15C;
};

extern "C" void mMovieFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mMovieFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" int adhoc__readWordAt0x10_002FE250(S *arg0);

extern "C" void MMovieFace__setUnUpdate(void *arg0, void *arg1, int count, void *name)
{
    s32 sp[4];
    s32 flag = 1;

    if (count > 0) {
        hInt__initHandleFromCast(sp, name);
        flag = adhoc__readWordAt0x10_002FE250((S *)sp[0]) != 0;
        HInt__dtor(sp, 2);
    }
    mMovieFace__initHandleFromCast(sp, arg1);
    ((S *)sp[0])->unk15C = flag;
    mMovieFaceHandle__destroy(sp, 2);
}
