#include "types.h"
#include "gt4/RaceBase.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 startup__destroyAndDeleteIfOwned_00101078(void *, s32);             /* extern */
s32 SceneCameraBase__structor_0(void *, s32);             /* extern */
s32 func_00574DA8(s32, s32);                /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceBase__vtable[];
void RaceBase__dtor(void *self, s32 deleteFlags) {
    ((struct RaceBase *)self)->unk64 = (s32)RaceBase__vtable;
    func_00574DA8(self + 0xCE4, 2);
    SceneCameraBase__structor_0(self + 0x80, 2);
    startup__destroyAndDeleteIfOwned_00101078(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
