#include "types.h"

extern char D_00846918[];

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void func_00461D78(f32 v);

extern "C" void func_00462240(f32 v) {
    acquireLock(D_00846918);
    func_00461D78(v);
    releaseLock(D_00846918);
}
