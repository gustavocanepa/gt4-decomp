#include "types.h"
struct Obj;
extern "C" s64 race__readDoublewordAt0x0Via0x8(Obj *) throw();
extern "C" s64 func_00449F68(Obj *, s32) throw();
extern "C" s32 func_00449FA0(Obj *o, u64 key) {
    s32 cnt = 0;
    s32 i = 0;
    s32 n = (s32)race__readDoublewordAt0x0Via0x8(o);
    while (i < n) {
        s64 v = func_00449F68(o, i);
        s64 hi = (s64)((u64)v & 0xFFFFFFFF00000000ULL) >> 32;
        if (key == hi) cnt++;
        i++;
        if (key < hi) break;
    }
    return cnt;
}
