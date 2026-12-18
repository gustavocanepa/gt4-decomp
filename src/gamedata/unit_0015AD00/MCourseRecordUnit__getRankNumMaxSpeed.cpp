#include "types.h"

struct H {
    char pad0[0x10];
    s32 p10;
};

extern "C" void mCourseRecordUnitHandle__destroy(void *arg0, int arg1);
extern "C" void *mCourseRecordUnit__initHandleFromCast(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" s32 func_004334B0(s32 arg0);

static inline H *get(H **p) {
    return *p;
}

extern "C" void MCourseRecordUnit__getRankNumMaxSpeed(s32 *arg0) {
    H *tmp[4];
    s32 buf0[4];
    s32 *pb;
    s32 v;
    s32 newVal;
    s32 oldVal;
    mCourseRecordUnit__initHandleFromCast(tmp);
    v = func_004334B0(get(tmp)->p10);
    pb = buf0;
    adhoc__boxInt(pb, v);
    if (arg0 != pb) {
        newVal = *pb;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(pb, 2);
    mCourseRecordUnitHandle__destroy(tmp, 2);
}
