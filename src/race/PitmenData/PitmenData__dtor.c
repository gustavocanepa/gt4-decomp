#include "types.h"
#include "gt4/PitmenData.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_003D59F8();                            /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char PitmenData__vtable[];
void PitmenData__dtor(struct PitmenData *self, s32 deleteFlags) {
    self->unk6C = (s32)PitmenData__vtable;
    func_003D59F8();
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
