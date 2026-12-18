#include "types.h"
#include "gt4/RaceArcadeDemo.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 RaceArcade__dtor(void *, s32);             /* extern */
s32 RacePause__dtor(s32, s32);                /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceArcadeDemo__vtable[];
void RaceArcadeDemo__dtor(void *self, s32 deleteFlags) {
    ((struct RaceArcadeDemo *)self)->unk64 = (s32)RaceArcadeDemo__vtable;
    RacePause__dtor(self + 0x24100, 2);
    RaceArcade__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
