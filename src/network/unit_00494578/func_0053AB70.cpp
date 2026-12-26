#include "types.h"

#include "list_request.h"

extern "C" s32 func_0053AB70(TimeStamp *arg0, unsigned *arg1) {
    TimeStamp *p = arg0;
    unsigned *q = arg1;
    if (p == 0) {
        return 2;
    }
    if (q == 0) {
        return 2;
    }
    u32 t = p->seconds;
    u32 k = 1000000;
    s32 ret = 0;
    *q = t;
    *q = t + p->microseconds / k;
    return ret;
}
