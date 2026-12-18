#include "types.h"

extern "C" s64 media__adjustArg0By0x24ToAdjustArg0By0xD(s32 arg0);

extern "C" s32 func_001CFE20(void *arg0) {
    char *self = (char *)arg0;
    if ((u16)(*(u16 *)(self + 0x48) & 1) != 0) {
        return *(s32 *)(self + 0x14C);
    }
    s64 t = media__adjustArg0By0x24ToAdjustArg0By0xD((s32)arg0) << 9;
    s32 r = (s32)(t >> 32);
    return r & 1;
}
