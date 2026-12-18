#include "types.h"
#include "gt4/RaceBasicWithRaceDisplay.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 RaceBasic__dtor(void *, s32);             /* extern */
s32 RaceDisplay__dtor(s32, s32);                /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceBasicWithRaceDisplay__vtable[];
void RaceBasicWithRaceDisplay__dtor(void *self, s32 deleteFlags) {
    ((struct RaceBasicWithRaceDisplay *)self)->unk64 = (s32)RaceBasicWithRaceDisplay__vtable;
    RaceDisplay__dtor(self + 0xE440, 2);
    RaceBasic__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
