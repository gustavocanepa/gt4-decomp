#include "types.h"

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" s32 func_0058CF08(void);

extern "C" char D_0064C880[];

extern "C" s32 func_005525F0(void) {
    s32 s1;

    acquireLock(D_0064C880);
    s1 = func_0058CF08();
    releaseLock(D_0064C880);
    return s1;
}
