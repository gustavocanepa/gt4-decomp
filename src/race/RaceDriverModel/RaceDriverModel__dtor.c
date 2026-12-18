#include "types.h"
#include "gt4/RaceDriverModel.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceDriverModel__vtable[];
void HumanModel__dtor(void *, s32);
void func_005C1628(void *);
void RaceDriverModel__dtor(struct RaceDriverModel *self, s32 deleteFlags) {
    self->unk7DC = (s32)RaceDriverModel__vtable;
    HumanModel__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
