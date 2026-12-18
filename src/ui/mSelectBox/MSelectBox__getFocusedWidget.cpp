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

extern "C" void mSelectBox__initHandleFromCast(void *);
extern "C" s32 ui__passWordAt0xBCAsSecondArg(s32);
extern "C" void RefHandle__initRetained_00309348(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void mSelectBoxHandle__destroy(void *, s32);

extern "C" void MSelectBox__getFocusedWidget(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    mSelectBox__initHandleFromCast(buf0);
    t1 = ui__passWordAt0xBCAsSecondArg(buf0[0]);
    p_s2 = buf1;
    if (t1 != 0) {
        buf2[0] = t1;
        RefHandle__initRetained_00309348(p_s2, buf2);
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
        RefHandle__destroy_00309378(p_s2, 0x2);
    }
    mSelectBoxHandle__destroy(buf0, 0x2);
}
