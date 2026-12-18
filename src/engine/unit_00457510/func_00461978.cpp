#include "types.h"
extern "C" char D_008468E8[];
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_00461808(void *s, int a, float f, int b);
extern "C" int func_00461928(void *s, int a, float f, int b);
extern "C" void func_00461978(void *s, int a, int b, float f) {
    int r;
    acquireLock(D_008468E8);
    r = func_00461928(s, a, f, b);
    if (r >= 0) {
        func_00461808((void *)r, a, f, b);
    }
    releaseLock(D_008468E8);
}
