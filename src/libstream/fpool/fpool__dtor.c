#include "types.h"
#include "gt4/fpool.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 free(s32);                         /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char fpool__vtable[];
void fpool__dtor(struct fpool *self, s32 deleteFlags) {
    self->unk1C = (s32)fpool__vtable;
    free(self->unk10);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
