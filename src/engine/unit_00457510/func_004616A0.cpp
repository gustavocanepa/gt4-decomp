#include "types.h"

extern char D_008468E8[];

extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_00461068(s32);
extern "C" void func_004611B0(void);

extern "C" void func_004616A0(void) {
    acquireLock(D_008468E8);
    func_00461068(1);
    func_004611B0();
    releaseLock(D_008468E8);
}
