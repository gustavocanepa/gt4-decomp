#include "types.h"
#include "gt4/RaceInformation.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceInformation__vtable[];
void func_00446FC8(void *, s32);
void func_005C1628(void *);
void RaceInformation__dtor(struct RaceInformation *self, s32 deleteFlags) {
    self->unk12C = (s32)RaceInformation__vtable;
    func_00446FC8(self, 2);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
