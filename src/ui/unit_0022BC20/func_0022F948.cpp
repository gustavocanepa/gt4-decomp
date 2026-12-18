#include "types.h"

struct Obj {
    char pad0[0x44];
    s32 flag;
    char lock[4];
};

extern "C" void acquireLock(void *lock);
extern "C" void releaseLock(void *lock);

extern "C" void func_0022F948(Obj *self) {
    acquireLock(self->lock);
    self->flag = 1;
    releaseLock(self->lock);
}
