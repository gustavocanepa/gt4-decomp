#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 SPEC_DATABASE__CarEquipments__setVariationOrder(s32, s32);                /* extern */
s32 race__resetVptrAndDeleteIfOwned_0044CF90(s32 *, s32);              /* extern */
s32 func_005C1628(s32 *);                       /* extern */

extern char SettingSerialize__vtable[];
void SettingSerialize__dtor(s32 *self, s32 deleteFlags) {
    *self = (s32)SettingSerialize__vtable;
    SPEC_DATABASE__CarEquipments__setVariationOrder(self + 2, 2);
    race__resetVptrAndDeleteIfOwned_0044CF90(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
