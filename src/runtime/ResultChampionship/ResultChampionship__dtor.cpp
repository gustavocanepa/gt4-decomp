#include "gt4/ResultChampionship.h"
extern "C" void ResultArcade__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *ResultChampionship__vtable;

extern "C" void ResultChampionship__dtor(struct ResultChampionship *self, int deleteFlags) {
    self->unkC_pvoid = &ResultChampionship__vtable;
    ResultArcade__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
