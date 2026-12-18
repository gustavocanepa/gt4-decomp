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
extern "C" void mGameInputButton__allocateHandle(void *);
extern "C" s32 func_0055F1E0(s32);
extern "C" void func_0055F198(s32, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mGameInputButtonHandle__destroy(void *, s32);
extern "C" void mGameInputDataHandle__destroy(void *, s32);

extern "C" void MGameInputData__get_button(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    mGameInputData__initHandleFromCast(buf0);
    p_s2 = buf1;
    mGameInputButton__allocateHandle(p_s2);
    v_s0 = *p_s2;
    func_0055F198(v_s0 + 0x10, func_0055F1E0(buf0[0] + 0x14));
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
    mGameInputButtonHandle__destroy(p_s2, 0x2);
    mGameInputDataHandle__destroy(buf0, 0x2);
}
