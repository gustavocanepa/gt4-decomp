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

extern "C" void * mDemonstration__initHandleFromCast(void *);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mDemonstrationHandle__destroy(void *, s32);

extern "C" void MDemonstration__get_restart_from_beginning(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    mDemonstration__initHandleFromCast(p_s2);
    adhoc__boxInt(buf0, *(s32 *)((char *)*(s32 *)((char *)*p_s2 + 0x10) + 0x60) != 0);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 0x2);
    mDemonstrationHandle__destroy(p_s2, 0x2);
}
