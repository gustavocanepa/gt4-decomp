#include "types.h"

struct Blk36 {
    s32 w[9];
};

extern "C" void acquireLock(s32 a0);
extern "C" void releaseLock(s32 a0);
extern "C" void func_0060EC88(void *self, int arg1);

extern "C" void *func_004F48E8(void *arg0, s32 arg1) {
    Blk36 b;
    Blk36 a;
    char *s2;
    char *base;
    char *e;
    s32 n;

    s2 = (char *)arg1 + 8;
    acquireLock((s32)s2);
    base = (char *)arg1 + 0x39A4;
    n = *(s32 *)(base + 4);
    e = base + n * 0x24;
    a = *(Blk36 *)(e + 0xC);
    func_0060EC88(base, 1);
    b = a;
    releaseLock((s32)s2);
    *(Blk36 *)arg0 = b;
    return arg0;
}
