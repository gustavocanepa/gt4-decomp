#include "types.h"

struct RefCounter {
    s32 ref;
};

struct S {
    char pad[0x10];
};

extern "C" void mRunViewerHandle__destroy(void *arg0, int arg1);
extern "C" void mRunViewer__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" int adhoc__readWordAt0x10_002FE250(S *arg0);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MRunViewer__getEntryCarColorIndex(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 *p_s1;
    s32 base;
    s32 idx;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mRunViewer__initHandleFromCast(buf0, arg1);
        p_s3 = buf1;
        hInt__initHandleFromCast(p_s3, arg3);
        base = *(s32 *)((char *)buf0[0] + 0x10);
        idx = adhoc__readWordAt0x10_002FE250((S *)p_s3[0]);
        p_s1 = buf2;
        adhoc__boxInt(p_s1, *(void **)((char *)(idx * 0x44 + base) + 0x40));
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        HInt__dtor(p_s3, 0x2);
        mRunViewerHandle__destroy(buf0, 0x2);
    }
}
