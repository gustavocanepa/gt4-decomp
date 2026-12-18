#include "types.h"
#include "gt4/LicenseConcourse.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 Concourse__dtor(void *, s32);             /* extern */
s32 free(s32);                         /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char LicenseConcourse__vtable[];
void LicenseConcourse__dtor(struct LicenseConcourse *self, s32 deleteFlags) {
    s32 temp_v1;

    self->unk10 = (s32)LicenseConcourse__vtable;
    temp_v1 = self->unk80;
    if (temp_v1 != 0) {
        free(temp_v1);
    }
    Concourse__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
