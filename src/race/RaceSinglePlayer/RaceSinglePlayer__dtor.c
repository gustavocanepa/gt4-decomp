#include "types.h"
#include "gt4/RaceSinglePlayer.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 GranTurismo4__GameObjectBase__delControl(void *, s32);                         /* extern */
s32 RaceBasicWithRaceDisplay__dtor(void *, s32);             /* extern */
s32 SimplePause__dtor(void *, s32);             /* extern */
s32 RaceInput__dtor(s32, s32);                /* extern */
s32 func_0055FA30(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceSinglePlayer__vtable[];
void RaceSinglePlayer__dtor(void *self, s32 deleteFlags) {
    s32 temp_s1;

    temp_s1 = self + 0x123CC;
    ((struct RaceSinglePlayer *)self)->unk64 = (s32)RaceSinglePlayer__vtable;
    GranTurismo4__GameObjectBase__delControl(self, temp_s1);
    RaceInput__dtor(temp_s1, 2);
    func_0055FA30(self + 0x1238C, 2);
    SimplePause__dtor(self + 0x12380, 2);
    RaceBasicWithRaceDisplay__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
