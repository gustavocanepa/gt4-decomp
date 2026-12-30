#include "types.h"
long long func_00440B18(const char *);
void func_00440B50(char *a, long long b, s32 c);
void func_00440A68(char *arg0, s32 arg1, s32 arg2) {
    s32 i;
    char *p;
    s64 m;
    if (arg1 != 0) {
        func_00440B50(arg0, func_00440B18((const char *)arg1), arg2);
        return;
    }
    p = arg0 + 0x3F8;
    for (i = 0; i < 3; i++) {
        *(s64 *)p = -1;
        p -= 0x178;
    }
}
