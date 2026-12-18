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

extern "C" void mGameInputData__initHandleFromCast(void *);
extern "C" void mGameInputAnalog__allocateHandle(void *);
extern "C" void func_0055EF80(s32, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mGameInputAnalogHandle__destroy(void *, s32);
extern "C" void mGameInputDataHandle__destroy(void *, s32);

extern "C" void MGameInputData__get_analog(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    mGameInputData__initHandleFromCast(buf0);
    p_s2 = buf1;
    mGameInputAnalog__allocateHandle(p_s2);
    func_0055EF80(*p_s2 + 0x10, buf0[0] + 0x18);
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
    mGameInputAnalogHandle__destroy(p_s2, 0x2);
    mGameInputDataHandle__destroy(buf0, 0x2);
}
