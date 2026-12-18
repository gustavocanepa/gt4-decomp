#include "types.h"

struct Obj {
    s32 lock;
    s32 unk4;
    s32 active;
    s32 dirty;
};

extern "C" void gamedata__forwardWordAt0x0ToAcquireLock(Obj *);
extern "C" void func_005767E0(s32);
extern "C" void gamedata__forwardWordAt0x0ToReleaseLock(Obj *);

extern "C" void func_00154C18(Obj *self) {
    if (self->active != 0) {
        gamedata__forwardWordAt0x0ToAcquireLock(self);
        self->dirty = 1;
        func_005767E0(self->lock);
        gamedata__forwardWordAt0x0ToReleaseLock(self);
    }
}
