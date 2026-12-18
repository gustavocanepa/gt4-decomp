#include "types.h"

struct Obj {
    char pad[0x14];
    void *unk14;
};

extern "C" char RaceDisplayObjectBase__vtable;
extern "C" void RaceDisplayObjectBase__unload(Obj *arg0, s32 arg1);
extern "C" void func_005C1628(Obj *arg0);

extern "C" void RaceDisplayObjectBase__dtor(Obj *self, s32 deleteFlags) {
    self->unk14 = &RaceDisplayObjectBase__vtable;
    RaceDisplayObjectBase__unload(self, deleteFlags);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
