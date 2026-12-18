#include "types.h"
#include "gt4/RaceTrainingBase.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 RacePause__dtor(s32, s32);                /* extern */
s32 RaceSinglePlayer__dtor(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceTrainingBase__vtable[];
void RaceTrainingBase__dtor(void *self, s32 deleteFlags) {
    ((struct RaceTrainingBase *)self)->unk64 = (s32)RaceTrainingBase__vtable;
    RacePause__dtor(self + 0x125C0, 2);
    RaceSinglePlayer__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
