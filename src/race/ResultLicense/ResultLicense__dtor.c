#include "types.h"
#include "gt4/ResultLicense.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 ResultArcade__dtor(void *, s32);             /* extern */
s32 func_003E1BC0();                            /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char ResultLicense__vtable[];
void ResultLicense__dtor(struct ResultLicense *self, s32 deleteFlags) {
    self->unkC = (s32)ResultLicense__vtable;
    func_003E1BC0();
    ResultArcade__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
