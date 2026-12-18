#include "types.h"
#include "gt4/RaceLanControlManager.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceLanControlManager__vtable[];
void func_0055ED40(void *, s32);
void func_005C1628(void *);
void RaceLanControlManager__dtor(struct RaceLanControlManager *self, s32 deleteFlags) {
    self->unk3C = (s32)RaceLanControlManager__vtable;
    func_0055ED40(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
