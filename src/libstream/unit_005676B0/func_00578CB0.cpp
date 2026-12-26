#include "types.h"
extern "C" void *malloc(s32);
extern "C" void func_00577F80(void);
extern "C" void *func_00578CB0(s32 size) {
    void *p;
    while ((p = malloc(size)) == 0) {
        func_00577F80();
    }
    return p;
}
