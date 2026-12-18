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

extern "C" void mCourseRecordUnit__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void race__pass1AsArg2(s32, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mCourseRecordUnitHandle__destroy(void *, s32);

extern "C" void MCourseRecordUnit__deleteEntryMaxSpeed(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 v_s1;
    if (arg2 > 0) {
        mCourseRecordUnit__initHandleFromCast(buf0);
        p_s0 = buf1;
        hInt__initHandleFromCast(p_s0, arg3);
        v_s1 = *(s32 *)((char *)buf0[0] + 0x10);
        race__pass1AsArg2(v_s1, adhoc__readWordAt0x10_002FE250(*p_s0));
        HInt__dtor(p_s0, 0x2);
        mCourseRecordUnitHandle__destroy(buf0, 0x2);
    }
}
