#include "gt4/ResultLinkBattle.h"
extern "C" void ResultArcade__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *ResultLinkBattle__vtable;

extern "C" void ResultLinkBattle__dtor(struct ResultLinkBattle *self, int deleteFlags) {
    self->unkC = &ResultLinkBattle__vtable;
    ResultArcade__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
