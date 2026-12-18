#include "types.h"

extern "C" void RefHandle__initRetained_00309348(s32 arg0, s32 *arg1);

extern "C" void RefHandle__initEmpty_002FA120(s32 arg0) {
    s32 local = 0;
    RefHandle__initRetained_00309348(arg0, &local);
}
