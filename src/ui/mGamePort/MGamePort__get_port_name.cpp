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

extern "C" void mGamePort__initHandleFromCast(void *);
extern "C" void hString__allocateHandle(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void mGamePortHandle__destroy(void *, s32);

extern "C" void MGamePort__get_port_name(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    mGamePort__initHandleFromCast(buf0);
    p_s2 = buf1;
    hString__allocateHandle(p_s2, buf0[0] + 0xc4);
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
    hStringHandle__destroy(p_s2, 0x2);
    mGamePortHandle__destroy(buf0, 0x2);
}
