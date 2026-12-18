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

extern char D_0084248C[];
extern char D_00842490[];
extern "C" void acquireLock(void *);
extern "C" void func_00329180(s32);
extern "C" s32 ADHOC__PoolAllocator__GetDefault(void);
extern "C" void func_00329200(s32);
extern "C" void releaseLock(void *);

extern "C" s32 func_00326660(s32 *arg0) {
    char *v_s3;
    char *v_s0;
    s32 v_s2;
    v_s3 = (char *)&D_00842490;
    v_s0 = (char *)&D_0084248C;
    v_s2 = *(s32 *)(char *)v_s0;
    acquireLock(v_s3);
    func_00329180(*(s32 *)(char *)v_s0);
    *(s32 *)(char *)v_s0 = (s32)arg0;
    if (*(s32 *)(char *)v_s0 != ADHOC__PoolAllocator__GetDefault()) {
        func_00329200(*(s32 *)(char *)v_s0);
    }
    releaseLock(v_s3);
    return v_s2;
}
