#include "types.h"
#include "gt4/mOption.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 hObject__dtor(void *, s32);             /* extern */
s32 func_004362E0(s32, s32);                /* extern */
s32 free(void *);                      /* extern */

extern char mOption__vtable[];
void mOption__dtor(void *self, s32 deleteFlags) {
    ((struct mOption *)self)->unk4 = (s32)mOption__vtable;
    func_004362E0(self + 0x18, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        free(self);
    }
}
