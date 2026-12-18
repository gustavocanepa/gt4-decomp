#include "types.h"

struct Obj {
    char pad[0x80];
    s32 state;
    bool done() { return state == 3; }
};

extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_005767E0(void *);

extern "C" void func_004AF3A0(Obj *self) {
    acquireLock(self);
    if (!self->done())
        func_005767E0(self);
    releaseLock(self);
}
