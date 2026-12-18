#include "types.h"
#include "gt4/mRaceData.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 hObject__dtor(void *, s32);             /* extern */
s32 func_00446FC8(s32, s32);                /* extern */
s32 free(void *);                      /* extern */

extern char mRaceData__vtable[];
void mRaceData__dtor(void *self, s32 deleteFlags) {
    ((struct mRaceData *)self)->unk4 = (s32)mRaceData__vtable;
    func_00446FC8(self + 0x10, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        free(self);
    }
}
