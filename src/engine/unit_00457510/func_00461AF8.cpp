#include "types.h"

extern char D_008468E8[];

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);
extern "C" void func_00460FE0(f32 v);

extern "C" void func_00461AF8(f32 v) {
    acquireLock(D_008468E8);
    func_00460FE0(v);
    releaseLock(D_008468E8);
}
