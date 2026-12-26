#include "list_request.h"
extern TimeStamp D_0086B400;
extern "C" int func_0053B3C0();
extern "C" int func_0053ADE0(void *now) {
    TimeStamp *p = (TimeStamp *)now;
    if (!p) return 2;
    int r = func_0053B3C0();
    if (r) return 0x640;
    TimeStamp *src = &D_0086B400;
    p->seconds = src->seconds;
    p->microseconds = src->microseconds;
    return r;
}
