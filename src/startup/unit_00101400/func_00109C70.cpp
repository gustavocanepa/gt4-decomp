#include "types.h"

struct Obj;

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void func_001DC8F0(void *arg0);
extern "C" void func_001FA3D0(struct Obj *arg0);

struct Buf {
    struct Obj *ptr;
    char pad0[0xC];
};

extern "C" void func_00109C70(s32 arg0) {
    struct Buf buf;

    if (arg0 == 0xFF1B) {
        func_001DC8F0(&buf);
        func_001FA3D0(buf.ptr);
        mNetworkHandle__destroy(&buf, 2);
    }
}
