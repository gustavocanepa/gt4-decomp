#include "types.h"
extern "C" char D_008468E8[];
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_00461880(void *s, float x, int a, float y, int b);
extern "C" int func_00461928(void *s, int a, float f, int b);
extern "C" void func_00461A10(void *s, int a, int b, float x, float y) {
    int r;
    acquireLock(D_008468E8);
    r = func_00461928(s, a, y, b);
    if (r >= 0) {
        func_00461880((void *)r, x, a, y, b);
    }
    releaseLock(D_008468E8);
}
