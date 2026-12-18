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
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_0015F388(void *, s32);

extern "C" void MGame__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 newObject;
    s32 oldObject;
    func_0015F6B0(temporaryHandle, D_00622F4C);
    if (result != temporaryHandle) {
        newObject = temporaryHandle[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
    func_0015F388(temporaryHandle, 0x2);
}
