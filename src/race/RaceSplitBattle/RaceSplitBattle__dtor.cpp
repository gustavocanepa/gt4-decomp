#include "types.h"

struct Obj {
    char pad0[0x64];
    void *vtbl;
};

extern char RaceSplitBattle__vtable[];

extern "C" void RaceSplitBattleBase__dtor(Obj *self, int flags);
extern "C" void RaceSplitDisplay__dtor(void *self, int flags);
extern "C" void func_005C1628(void *p);

extern "C" void RaceSplitBattle__dtor(Obj *self, int flags) {
    self->vtbl = RaceSplitBattle__vtable;
    RaceSplitDisplay__dtor((char *)self + 0x26D80, 2);
    RaceSplitBattleBase__dtor(self, 0);
    if (flags & 1) {
        return func_005C1628(self);
    }
}
