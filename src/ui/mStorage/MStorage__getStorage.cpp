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

extern "C" void hInt__initHandleFromCast(void *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void func_002405A8(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mStorageHandle__destroy(void *, s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MStorage__getStorage(s32 *arg0, void *arg1, s32 arg2) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if ((s32)arg1 > 0) {
        hInt__initHandleFromCast(buf0, arg2);
        t1 = adhoc__readWordAt0x10_002FE250(buf0[0]);
        p_s2 = buf1;
        func_002405A8(p_s2, t1);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mStorageHandle__destroy(p_s2, 0x2);
        HInt__dtor(buf0, 0x2);
    }
}
