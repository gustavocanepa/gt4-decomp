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

extern "C" void * func_0015F3E0(void *);
extern "C" void * func_0018FC68(void *, s32);
extern "C" void func_0018FEE8(s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void func_0017FAD0(void *, s32);
extern "C" void func_0015F388(void *, s32);

extern "C" void MGame__getOption(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    func_0015F3E0(buf0);
    p_s2 = buf1;
    func_0018FC68(p_s2, (0x38cb0 + *(s32 *)((char *)buf0[0] + 0x10)));
    func_0018FEE8(*p_s2);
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
    func_0017FAD0(p_s2, 0x2);
    func_0015F388(buf0, 0x2);
}
