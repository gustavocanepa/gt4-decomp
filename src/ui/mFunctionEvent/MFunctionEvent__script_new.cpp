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

extern "C" void RefHandle__initEmpty_002FA120(void *);
extern "C" void func_0020D738(void *, void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mFunctionEventHandle__destroy(void *, s32);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);

extern "C" void MFunctionEvent__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s2;
    s32 newObject;
    s32 oldObject;
    p_s2 = buf2;
    RefHandle__initEmpty_002FA120(p_s2);
    func_0020D738(temporaryHandle, p_s2, 0);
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
    mFunctionEventHandle__destroy(temporaryHandle, 0x2);
    hFunctionObjectHandle__destroy(p_s2, 0x2);
}
