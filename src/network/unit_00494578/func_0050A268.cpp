#include "network_memory.h"
typedef int s32;

struct Obj {
    char pad[0x6C];
    void *data;
    s32 unk70;
};


extern "C" s32 func_0050A268(Obj **arg0, s32 arg1) {
    s32 temp_v0;

    if (func_00538BF8((void **)arg0, 0x74) != 0) {
        return -4;
    }
    temp_v0 = func_00538BF8(&(*arg0)->data, arg1);
    if (temp_v0 != 0) {
        func_00538C68((void **)arg0);
        return -4;
    }
    (*arg0)->unk70 = arg1;
    return temp_v0;
}
