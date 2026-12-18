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
extern "C" void * func_001C0E78(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void func_001BFE50(void *, s32);
extern "C" void func_0015F388(void *, s32);

extern "C" void MGame__get_favorite_course(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    func_0015F3E0(p_s2);
    func_001C0E78(buf0, (0x38a70 + *(s32 *)((char *)*p_s2 + 0x10)));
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
    func_001BFE50(buf0, 0x2);
    func_0015F388(p_s2, 0x2);
}
