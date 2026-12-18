#include "types.h"
#include "gt4/HumanModel.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 HumanModel__virtual_03();                            /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char HumanModel__vtable[];
void HumanModel__dtor(struct HumanModel *self, s32 deleteFlags) {
    self->unk7DC = (s32)HumanModel__vtable;
    HumanModel__virtual_03();
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
