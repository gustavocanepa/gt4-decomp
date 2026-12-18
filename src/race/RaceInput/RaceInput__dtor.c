#include "types.h"
#include "gt4/RaceInput.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_003467A0(void *, s32);             /* extern */
s32 race__destroyAndDeleteIfOwned_0043A108(void *, s32);             /* extern */
s32 func_0055F738(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceInput__vtable[];
void RaceInput__dtor(void *self, s32 deleteFlags) {
    ((struct RaceInput *)self)->unkD0_s32 = (s32)RaceInput__vtable;
    race__destroyAndDeleteIfOwned_0043A108(self + 0x1A0, 2);
    race__destroyAndDeleteIfOwned_0043A108(self + 0x170, 2);
    func_003467A0(self + 0xD4, 2);
    func_0055F738(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
