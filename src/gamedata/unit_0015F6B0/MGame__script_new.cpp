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

extern s32 D_00622F4C;
extern "C" void func_0015F6B0(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mGameHandle__destroy(void *, s32);

extern "C" void MGame__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 newObject;
    s32 oldObject;
    func_0015F6B0(temporaryHandle, D_00622F4C);
    if (result != temporaryHandle) {
        newObject = temporaryHandle[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
    mGameHandle__destroy(temporaryHandle, 0x2);
}
