#include "types.h"
extern char D_00842490[];
extern void **D_0084248C;
extern "C" void acquireLock(s32 a0);
extern "C" void func_00329180(void **a0);
extern "C" void releaseLock(s32 a0);
extern "C" void func_003266E8() {
    acquireLock((s32)D_00842490);
    func_00329180(D_0084248C);
    releaseLock((s32)D_00842490);
}
