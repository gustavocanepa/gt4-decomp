#include "types.h"

extern char D_008468E8[];

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void func_00461068(s32 on);

extern "C" void func_00461AB8(void) {
    acquireLock(D_008468E8);
    func_00461068(1);
    releaseLock(D_008468E8);
}
