#include "types.h"

extern void func_0032C778(void *, void *, void *, void *);
extern void func_003065F0(void *, void *);
extern void RefHandle__destroy_0032C4B0(void *, s32);
extern char D_002F3728[], D_002F3720[];

void func_002F3730(void *arg0, void *arg1, void *arg2, void *arg3)
{
    char buf[0x10];

    if (arg2 == 0) {
        arg2 = D_002F3728;
    }
    if (arg3 == 0) {
        arg3 = D_002F3720;
    }

    func_0032C778(buf, arg1, arg2, arg3);
    func_003065F0(arg0, buf);
    RefHandle__destroy_0032C4B0(buf, 2);
}
