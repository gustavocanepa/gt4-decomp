#include "types.h"
#include "gt4/DynamicsConductor.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 EnemyLineProcessorOld__dtor(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char DynamicsConductor__vtable[];
void DynamicsConductor__dtor(void *self, s32 deleteFlags) {
    ((struct DynamicsConductor *)self)->unk10140 = (s32)DynamicsConductor__vtable;
    EnemyLineProcessorOld__dtor(self + 0xDA50, 2);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
