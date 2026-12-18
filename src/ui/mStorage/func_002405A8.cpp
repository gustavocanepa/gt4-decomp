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

extern "C" void * mStorageHD__structor_0(void *);
extern "C" void mStorageHandle__copyRetained(void *, void *);
extern "C" void mStorageHDHandle__destroy(void *, s32);
extern "C" void * mStorageMC__structor_0(void *);
extern "C" void mStorageMCHandle__destroy(void *, s32);

extern "C" void * func_002405A8(s32 *arg0, void *arg1) {
    s32 buf0[4];
    if (arg1 == 0) {
        mStorageHD__structor_0(buf0);
        *(s32 *)((char *)buf0[0] + 0x10) = 0;
        mStorageHandle__copyRetained(arg0, buf0);
        mStorageHDHandle__destroy(buf0, 0x2);
    } else {
        mStorageMC__structor_0(buf0);
        *(s32 *)((char *)buf0[0] + 0x10) = (s32)arg1;
        mStorageHandle__copyRetained(arg0, buf0);
        mStorageMCHandle__destroy(buf0, 0x2);
    }
    return arg0;
}
