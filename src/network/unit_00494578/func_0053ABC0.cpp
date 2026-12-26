#include "types.h"

#include "list_request.h"

extern "C" s32 func_0053ABC0(TimeStamp *arg0, u32 *arg1) {
    TimeStamp *p = arg0;
    u32 *q = arg1;
    s32 ret = 2;

    if (p == 0) {
        return 2;
    }
    if (q == 0) {
        return 2;
    }
    u32 t = p->seconds;
    ret = 0x641;
    if (t > 0x418935) {
        return ret;
    }
    ret = 0;
    *q = t * 1000 + p->microseconds / 1000;
    return ret;
}
