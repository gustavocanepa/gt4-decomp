#include "types.h"

struct Obj {
    char pad0[0x698];
    s32 unk698;
};

extern "C" void acquireLock(Obj *self);
extern "C" void releaseLock(Obj *self);

extern "C" void func_001D2610(Obj *self, s32 value) {
    acquireLock(self);
    self->unk698 = value;
    releaseLock(self);
}
