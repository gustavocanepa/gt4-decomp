#include "types.h"
#include "gt4/RaceEntryBase.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_003B6C98();                            /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceEntryBase__vtable[];
void RaceEntryBase__dtor(struct RaceEntryBase *self, s32 deleteFlags) {
    self->unk20 = (s32)RaceEntryBase__vtable;
    func_003B6C98();
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
